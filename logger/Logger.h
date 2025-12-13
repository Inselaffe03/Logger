#pragma once

#include <condition_variable>
#include <functional>
#include <map>
#include <mutex>
#include <queue>
#include <string>
#include <thread>

#include "stringpool.h"

//Verbose Logging Makro, um automatisch mehr Informationen mitzugeben --> Nutzer muss nicht daran denken
#define vLOG(entry, tag) \
  Logger::getInstance().logWithContext((entry), (tag), __FILE__, __LINE__, __func__)

//einheitliches Normales loggen
#define LOG(entry, tag) \
  Logger::getInstance().log((entry), (tag))

#define REGISTER() \
    Logger::getInstance().registerTask([&](bool isPaused){ \
    (Logger::s_thread_local_pause).store(isPaused); \
   })

#define PAUSE() \
    Logger::getInstance().pause(); \

#define PAUSE(id) \
    Logger::getInstance().pause(id); \

#define RESUME() \
    Logger::getInstance().resume(); \

#define RESUME(id) \
    Logger::getInstance().resume(id); \


/// Logger Klasse als Singleton
class Logger {
public:

    inline static thread_local int s_thread_local_id{-1};
    inline static thread_local std::atomic<bool> s_thread_local_pause{false};

    /// @return Logger-Instance
    static Logger &getInstance() {
        static Logger instance;
        return instance;
    }

    /// delete Copyconstruktor and copy-asign
    Logger(const Logger &src) = delete;
    Logger &operator=(const Logger &rhs) = delete;

    /// @param entry String to be logged
    void log(std::string &&entry);

    /// @param entry String to be logged
    /// @param tag string for a TAG
    void log(std::string &&entry, std::string &&tag);

    /// Logging function for verbose Logging makro
    /// @param entry string to be loggedj
    /// @param tag string for a tag
    /// @param file __FILE__ --> currentFile
    /// @param line __LINE__ --> currentLine
    /// @param func __func__ --> current Function
    void logWithContext(std::string &&entry, std::string &&tag, const char *file, int line, const char *func);

    void pause();

    void pause(int id);

    void resume();

    void resume(int id);

    /// register a task and  return its ID
    /// @param taskCallBack callback function
    /// @return ID for the task
    int registerTask(std::function<void(bool)> taskCallBack);
    int registerTask(int ID, std::function<void(bool)> taskCallBack);

    bool isPaused();

    void internLog(std::string &&entry);

private:
    Logger();

    virtual ~Logger();

    std::ofstream openFileAndCollect();

    ///zentrale Schleife des Loggers, der die Thread-Synchronisation übernimmt
    ///wird als seperater thread im Konstruktor gestartet
    void processEntries();

    /// schreibt jeden Eintrag der queue in die datei
    /// @param queue strings to be logged
    /// @param ofs where to write the strings
    void processEntriesWriter(std::queue<std::pair<std::string, long>> &queue, std::ofstream &ofs) const;

    bool m_exit{false};
    std::atomic<bool> m_stop{false};
    std::mutex m_mutex;
    std::mutex m_mutex2;
    std::condition_variable m_condVar;
    std::queue<std::pair<std::string, time_t>> m_queue;
    ///nutzt string_view, um kopieren aus dem stringpool zu vermeiden (string_view => string pointer wrapper)
    StringPool m_stringPool;
    std::thread m_thread;

    //Tasks
    int m_nextClientId{0};
    std::map<int, std::function<void(bool)> > m_taskCallBacks;
    std::mutex m_taskCallBacksMutex;
};
