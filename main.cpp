#include "Logger.h"
#include <format>
#include <functional>
#include <iostream>
#include <ostream>
#include <thread>

#include "stringpool.h"

using namespace std;

void logSomeMessages(int id, Logger &logger){
  for(int i {0}; i < 10; i++){
   // logger.log(format("Log entry {} from thread {}", i, id));
    this_thread::sleep_for(chrono::seconds{1});
    logger.log("1", "DEBUG");
  }
}

int main(){
  Logger logger;
  vector<thread> threads;

  for(int i {0}; i < 10; i++){
    threads.emplace_back(logSomeMessages, i, ref(logger));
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
