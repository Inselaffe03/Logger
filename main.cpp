#include "Logger.h"
#include <format>
#include <functional>
#include <iostream>
#include <ostream>
#include <thread>

#include "logreader.h"
#include "stringpool.h"

using namespace std;

void logSomeMessages(int id){
  for(int i {0}; i < 10; i++){
    this_thread::sleep_for(chrono::seconds{1});
    LOG("1", "DEBUG");
  }
    Logger::getInstance().pause();
  this_thread::sleep_for(chrono::seconds{5});
  for(int i {0}; i < 10; i++){
    this_thread::sleep_for(chrono::seconds{1});
    LOG("2", "DEBUG2");
  }


  this_thread::sleep_for(chrono::seconds{5});

    Logger::getInstance().resume();
  for(int i {0}; i < 10; i++){
    this_thread::sleep_for(chrono::seconds{1});
    LOG("3", "DEBUG3");
  }

}

void logSomeMessages2(int id){
  for(int i {0}; i < 10; i++){
    this_thread::sleep_for(chrono::seconds{1});
  }
  Logger::getInstance().pause();
  this_thread::sleep_for(chrono::seconds{5});
  for(int i {0}; i < 10; i++){
    this_thread::sleep_for(chrono::seconds{1});
  }


  this_thread::sleep_for(chrono::seconds{5});

  Logger::getInstance().resume();
  for(int i {0}; i < 10; i++){
    this_thread::sleep_for(chrono::seconds{1});
  }

}


int main(){
  vector<thread> threads1;
  auto now = chrono::system_clock::now();
  for(int i {0}; i < 2;i++){
    threads1.emplace_back(logSomeMessages, i);
  }
  for(auto& t : threads1){
    t.join();
  }
  auto duration = chrono::system_clock::now() - now;
  cout << duration.count() << endl;

  now = chrono::system_clock::now();

  vector<thread> threads2;
  for(int i {0}; i < 2;i++){
    threads2.emplace_back(logSomeMessages2, i);
  }
  for(auto& t : threads2) {
    t.join();
  }
  duration = chrono::system_clock::now() - now;
  cout << duration.count() << endl;


  LogReader reader("log.txt");
  reader.printFile();


}
