#pragma once

#include <condition_variable>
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

class Logger{
public:

  static Logger& getInstance() {
    static Logger instance;
    return instance;
  }

  Logger(const Logger& src) = delete;
  Logger& operator=(const Logger& rhs) = delete;

  void log(std::string& entry);
  void log(std::string&& entry);

  void log(std::string&& entry, std::string&& tag);

  void logWithContext(std::string&& entry, std::string&& tag, const char* file, int line, const char* func);

private:
  Logger();
  virtual ~Logger();

  void processEntries();
  void processEntriesHelper(std::queue<std::string_view>& queue, std::ofstream& ofs) const;
  
  bool m_exit {false};
  std::mutex m_mutex;
  std::condition_variable m_condVar;
  std::queue<std::string_view> m_queue; ///nutzt string_view, um kopieren aus dem stringpool zu vermeiden (string_view => string pointer wrapper)
  StringPool m_stringPool;
  std::thread m_thread;
};
