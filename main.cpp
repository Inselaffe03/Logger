#include "Logger.h"
#include <format>
#include <functional>
#include <iostream>
#include <ostream>
#include <thread>

#include "stringpool.h"

using namespace std;

void logSomeMessages(int id){
  for(int i {0}; i < 10; i++){
   // logger.log(format("Log entry {} from thread {}", i, id));
    this_thread::sleep_for(chrono::seconds{1});
//    Logger::getInstance().log("1", "DEBUG");
    LOG("1", "DEBUG");
    vLOG("1", "DEBUG");
  }
}

int main(){
  vector<thread> threads;

  for(int i {0}; i < 10; i++){
    threads.emplace_back(logSomeMessages, i);
  }

  for(auto& t : threads){
    t.join();
  }
/*
  StringPool pool = StringPool();
  pool.addString("test");
  pool.addString("test");
  pool.addString("test");
  pool.addString("test");
  pool.addString("test");
  pool.addString("test");
  pool.addString("test2");
  pool.addString("test3");

  std::cout << pool.getAllKeyValuePairs() << std::endl;
  std::cout << pool.getPoolInformation()<< std::endl;
  */
}
