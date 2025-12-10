#include "Logger.h"
#include <format>
#include <functional>
#include <iostream>
#include <ostream>
#include <syncstream>
#include <thread>

#include "logreader.h"
#include "stringpool.h"

using namespace std;

void logSomeMessages(){
  atomic<bool> loggerPaused = false;

  // Register with the logger and provide a callback
  REGISTER(loggerPaused);

  for(int i {0}; i < 5; i++){
    this_thread::sleep_for(chrono::milliseconds{200});
    if (!loggerPaused.load()) {
      LOG(format("Message from task"), "PRE-PAUSE");
    }
  }

  this_thread::sleep_for(chrono::seconds(10));
  // One thread pauses the logger

  Logger::getInstance().pause();

  this_thread::sleep_for(chrono::seconds{2});

  for(int i {0}; i < 5; i++){
    this_thread::sleep_for(chrono::milliseconds{200});
    if (!loggerPaused.load()) {
      // This message should not be logged
      LOG(format("This should not appear from task"), "DURING-PAUSE");
    } else {
      cout << "Task " << " is holding back logs." << endl;
    }
  }

  this_thread::sleep_for(chrono::seconds{2});

  // One thread resumes the logger
  Logger::getInstance().resume();

  this_thread::sleep_for(chrono::milliseconds{500}); // wait for resume notification

  for(int i {0}; i < 5; i++){
    this_thread::sleep_for(chrono::milliseconds{200});
    if (!loggerPaused.load()) {
      LOG(format("Message from task"), "POST-RESUME");
    }
  }
}

int main(){
  vector<thread> threads1;
  auto now = chrono::system_clock::now();
  for(int i {0}; i < 2;i++){
    threads1.emplace_back(logSomeMessages);
  }
  for(auto& t : threads1){
    t.join();
  }

  LogReader reader("log.txt");
  reader.printFile();

  cout << "Main finished" << endl;
}
