#include "Logger.h"
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>
#include <format>
#include <iomanip>

using namespace std;

Logger::Logger() { m_thread = thread{&Logger::processEntries, this}; }

void Logger::pause() {
    unique_lock lock {m_mutex};
    m_stop = true;
    lock.unlock();


    //notify tasks via the callback
    std::lock_guard taskLock {m_taskCallBacksMutex};
    for (const auto& task : m_taskCallBacks) {
        task.second(true);
    }
}

void Logger::resume() {
    unique_lock lock {m_mutex};
    m_stop = false;
    lock.unlock();

    std::lock_guard taskLock {m_taskCallBacksMutex};
    for (const auto& task : m_taskCallBacks) {
        task.second(false);
    }
}

int Logger::registerTask(std::function<void(bool)> taskCallBack) {
    std::lock_guard taskLock {m_taskCallBacksMutex};
    int id = m_nextClientId++;
    m_taskCallBacks[id] = std::move(taskCallBack);
    s_thread_local_id = id;
    return id;
}


void Logger::log(std::string &&entry) {
    unique_lock lock{m_mutex};
    if (m_stop) {
       return;
    }
    m_queue.push(m_stringPool.addString(std::move(entry)));
    m_condVar.notify_all();
}

void Logger::log(std::string &&entry, std::string &&tag) {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%d-%m-%Y %H:%M:%S");
    auto now = oss.str();
    unique_lock lock{m_mutex};

    if (m_stop) {
        return;
    }

    std::string combined = format("[time: {}] | [{}] | intern ID {}| [message: {}]", now, tag,s_thread_local_id, entry);
    m_queue.push(m_stringPool.addString(std::move(combined)));
    m_condVar.notify_all();
}

void Logger::logWithContext(std::string &&entry,
                            std::string &&tag,
                            const char *file,
                            int line,
                            const char *func) {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%d-%m-%Y %H:%M:%S");
    auto now = oss.str();

    std::string combined = std::format(
        "[time: {}] | [{}] | [message: {}] | [file: {}] | [line: {}] | [func: {}]",
        now, tag, entry, file, line, func
    );

    std::unique_lock lock{m_mutex};
    if (m_stop) {
        return;
    }

    m_queue.push(m_stringPool.addString(std::move(combined)));
    m_condVar.notify_all();
}

Logger::~Logger() {
    //TODO: ggf muss hier gelockt werden, um stats in die datei zu schreiben. Bisher funktioniert es aber!
    ofstream logFile{"log.txt", ios::app};
    logFile << m_stringPool.getAllKeyValuePairs();
    logFile << m_stringPool.getPoolInformation(); {
        unique_lock lock{m_mutex};

        m_exit = true;
    }

    m_condVar.notify_all();

    m_thread.join();
}

void Logger::processEntries() {
    ofstream logFile{"log.txt", ios::app};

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

        queue<string_view> localQueue;
        localQueue.swap(m_queue);

        lock.unlock();

        processEntriesWriter(localQueue, logFile);
    }
}

void Logger::processEntriesWriter(queue<string_view> &queue, ofstream &ofs) const {
    while (!queue.empty()) {
        ofs << queue.front() << endl;
        queue.pop();
    }
}
