#include "Logger.h"
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string>
#include <syncstream>
#include <filesystem>

using namespace std;

Logger::Logger() { m_thread = thread{&Logger::processEntries, this}; }

void Logger::pause() {
    if (m_stop.exchange(true) == false) { //Only log if pause status changes
        std::string tmp {format("Logger paused [ID:{}]", s_thread_local_id)};
        internLog(std::move(tmp));
    }

    //notify tasks via the callback
    std::lock_guard taskLock {m_taskCallBacksMutex};
    for (const auto& task : m_taskCallBacks) {
        task.second(true);
    }
}

void Logger::pause(int id) {
    std::string tmp {format("Task paused [ID:{}]", s_thread_local_id)};
    internLog(std::move(tmp));

    //notify tasks via the callback
    std::lock_guard taskLock {m_taskCallBacksMutex};
    for (const auto& task : m_taskCallBacks) {
        if (task.first == id)
            task.second(true);
    }
}

void Logger::resume() {
    if (m_stop.exchange(false) == true) { //Only log if pause status changes
        std::string tmp {format("Logger resumed [ID:{}]", s_thread_local_id)};
        internLog(std::move(tmp));
    }

    std::lock_guard taskLock {m_taskCallBacksMutex};
    for (const auto& task : m_taskCallBacks) {
        task.second(false);
    }
}


void Logger::resume(int id) {
    std::string tmp {format("Task resumed [ID:{}]", s_thread_local_id)};
    internLog(std::move(tmp));

   std::lock_guard taskLock {m_taskCallBacksMutex};
    for (const auto& task : m_taskCallBacks) {
        if (task.first == id)
            task.second(false);
    }
}

int Logger::registerTask(std::function<void(bool)> taskCallBack) {
    std::lock_guard taskLock {m_taskCallBacksMutex};

    //only register if task hasn't registered yet
    if (s_thread_local_id == -1) {
        int id = m_nextClientId++;
        m_taskCallBacks[id] = std::move(taskCallBack);
        s_thread_local_id = id;

        std::string tmp {format("New Task registred [ID:{}]", s_thread_local_id)};
        internLog(std::move(tmp));

        //return new registered id
        return id;
    }

    //return old registered id
    return s_thread_local_id;
}

bool Logger::isPaused() {
    if (s_thread_local_id == -1) {
        return true;
    }

   return s_thread_local_pause.load();
}

void Logger::internLog(std::string &&entry) {
    unique_lock lock{m_mutex};
    auto t = std::time(nullptr);
    m_queue.emplace(entry, t);
    m_condVar.notify_all();
}

void Logger::log(std::string &&entry, std::string &&tag) {
    if (isPaused()) {
        std::string error;
        error.reserve(64 + entry.size());
        error = "FROM TASK ID [";
        error += std::to_string(s_thread_local_id);
        error += "]\nThe following tries to be logged during pause:\n ";
        error += entry;
        osyncstream{cerr} << error << endl;
        return;
    }

    auto t = std::time(nullptr);

    std::unique_lock lock{m_mutex};
    std::string combined;
    combined.reserve(32 + tag.size() + entry.size());
    combined = "[time: REPLACE] | [";
    combined += tag;
    combined += "] | [ID ";
    combined += std::to_string(s_thread_local_id);
    combined += "] | [message: ";
    combined += entry;
    combined += ']';

    m_queue.emplace(std::move(combined), t);
    m_condVar.notify_all();
}

void Logger::logWithContext(std::string &&entry,
                            std::string &&tag,
                            const char *file,
                            int line,
                            const char *func) {
    if (isPaused()) {
        std::string error {std::format("FROM TASK ID [{}]\nThe following tries to be logged during pause:\n {}", s_thread_local_id, entry)};
        osyncstream {cerr} << error << endl;
        return;
    }
    auto t = std::time(nullptr);

    std::string combined = std::format(
        "[time: {}] | [{}] | [ID {}] | [message: {}] | [file: {}] | [line: {}] | [func: {}]",
        "REPLACE", tag, s_thread_local_id,entry , file, line, func
    );

    std::unique_lock lock{m_mutex};
    m_queue.emplace(combined, t);
    m_condVar.notify_all();
}

Logger::~Logger() {
    {
        unique_lock lock{m_mutex};

        m_exit = true;
    }

    m_condVar.notify_all();

    m_thread.join();

    ofstream logFile{"log.txt", ios::app};
    logFile << m_stringPool.getAllKeyValuePairs();

}

std::ofstream Logger::openFileAndCollect() {
    std::fstream fs("log.txt", std::ios_base::in | std::ios_base::out | std::ios_base::ate);

    if (!fs.is_open()) {
        // File doesn't exist, create it
        return ofstream("log.txt", std::ios_base::app);
    }

    std::streamoff end_pos = fs.tellg();
    if (end_pos == 0) {
        return ofstream("log.txt", std::ios_base::app);
    }

    std::string line;
    std::string buffer;
    std::streamoff current_pos = end_pos;
    std::streamoff truncate_pos = -1;

    while (current_pos > 0) {
        current_pos--;
        fs.seekg(current_pos);
        char ch;
        fs.get(ch);

        if (ch == '\n' || current_pos == 0) {
            if (current_pos == 0 && ch != '\n') {
                buffer += ch;
            }
            if (!buffer.empty()) {
                std::reverse(buffer.begin(), buffer.end());
                line = buffer;
                buffer.clear();

                if (line == "#########################") {
                    truncate_pos = current_pos > 0 ? current_pos + 1 : 0;
                    break;
                }
                if (line.starts_with("Value: ")) {
                    std::string value = line.substr(7);
                    m_stringPool.addString(value, false);
                }
            }
        } else {
            buffer += ch;
        }
    }

    fs.close();

    if (truncate_pos != -1) {
        std::filesystem::resize_file("log.txt", truncate_pos);
    }

    return ofstream("log.txt", std::ios_base::app);
}

void Logger::processEntries() {
    ofstream logFile {openFileAndCollect()};


    if (logFile.fail()) {
        cerr << "Failed to open logFile." << endl;
    }

    unique_lock lock{m_mutex, defer_lock};

    while (true) {
        lock.lock();

        if (!m_exit) {
            m_condVar.wait(lock);
        } else {
            processEntriesWriter(m_queue, logFile);
            break;
        }

        queue<std::pair<std::string, time_t>> localQueue;
        localQueue.swap(m_queue);

        lock.unlock();

        processEntriesWriter(localQueue, logFile);
    }
}

void Logger::processEntriesWriter(queue<std::pair<std::string, time_t>> &queue, ofstream &ofs) {
    while (!queue.empty()) {
        auto &front = queue.front();
        std::string str = front.first;
        time_t t = front.second;

        auto tm = *std::localtime(&t);
        std::ostringstream oss;
        oss << std::put_time(&tm, "%d-%m-%Y %H:%M:%S");
        auto now = oss.str();

        auto pos = str.find("REPLACE");
        if (pos != std::string::npos) {
            str.replace(pos, 7, now);
        }
        pos = str.find("message: ");
        if (pos != std::string::npos) {
            pos += 9;
            string first = str.substr(pos);
            string second = str.substr(pos, first.length() - 1);

            string hash = m_stringPool.addString(second, true);

            str.replace(pos, second.length(), hash);
        }

        ofs << str << '\n';
        queue.pop();
    }
}
