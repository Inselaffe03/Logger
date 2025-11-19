#include "Logger.h"
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>

using namespace std;

Logger::Logger() { m_thread = thread{&Logger::processEntries, this}; }

void Logger::log(string entry) {
  unique_lock lock{m_mutex};
  m_queue.push(std::move(entry));
  m_condVar.notify_all();
}

Logger::~Logger() {
  {
    unique_lock lock{m_mutex};

    m_exit = true;
  }

  m_condVar.notify_all();

  m_thread.join();
}

void Logger::processEntries() {
  ofstream logFile{"log.txt"};

  if (logFile.fail()) {
    cerr << "Failed to open logFile." << endl;
  }

  unique_lock lock{m_mutex, defer_lock};

  while (true) {
    lock.lock();

    if (!m_exit) {
      m_condVar.wait(lock);
    } else {
      processEntriesHelper(m_queue, logFile);
      break;
    }

    queue<string> localQueue;
    localQueue.swap(m_queue);

    lock.unlock();

    processEntriesHelper(localQueue, logFile);
  }
}

void Logger::processEntriesHelper(queue<string> &queue, ofstream &ofs) const {
  while (!queue.empty()) {
    ofs << queue.front() << endl;
    queue.pop();
  }
}
