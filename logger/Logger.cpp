#include "Logger.h"
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string>
#include <syncstream>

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
    m_queue.push(m_stringPool.addString(std::move(entry), false));
    m_condVar.notify_all();
}

void Logger::log(std::string &&entry, std::string &&tag) {
    if (isPaused()) {
        std::string error {std::format("FROM TASK ID [{}]\nThe following tries to be logged during pause:\n {}", s_thread_local_id, entry)};
        osyncstream {cerr} << error << endl;
        return;
    }

    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%d-%m-%Y %H:%M:%S");
    auto now = oss.str();
    unique_lock lock{m_mutex};

    std::string combined = format("[time: {}] | [{}] | [intern ID {}] | [message: {}]",
        now, tag,s_thread_local_id, m_stringPool.addString(entry, true));

    m_queue.push(combined);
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
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%d-%m-%Y %H:%M:%S");
    auto now = oss.str();

    std::string combined = std::format(
        "[time: {}] | [{}] | [intern ID {}] | [message: {}] | [file: {}] | [line: {}] | [func: {}]",
        now, tag, s_thread_local_id,m_stringPool.addString(entry,true), file, line, func
    );

    std::unique_lock lock{m_mutex};
    m_queue.push(combined);
    m_condVar.notify_all();
}

Logger::~Logger() {
    //TODO: ggf muss hier gelockt werden, um stats in die datei zu schreiben. Bisher funktioniert es aber!
    ofstream logFile{"log.txt", ios::app};
    logFile << m_stringPool.getAllKeyValuePairs();

    {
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

        queue<std::string> localQueue;
        localQueue.swap(m_queue);

        lock.unlock();

        processEntriesWriter(localQueue, logFile);
    }
}

void Logger::processEntriesWriter(queue<std::string> &queue, ofstream &ofs) const {
    while (!queue.empty()) {
        ofs << queue.front() << endl;
        queue.pop();
    }
}
