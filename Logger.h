#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <string>
#include <thread>

class Logger{
public:
  Logger();
  
  virtual ~Logger();

  Logger(const Logger& src) = delete;
  Logger& operator=(const Logger& rhs) = delete;

  void log(std::string entry);

private:

  void processEntries();
  void processEntriesHelper(std::queue<std::string>& queue, std::ofstream& ofs) const;
  
  bool m_exit {false};
  std::mutex m_mutex;
  std::condition_variable m_condVar;
  std::queue<std::string> m_queue; 
  std::thread m_thread;
};
