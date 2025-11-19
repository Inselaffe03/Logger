#include "Logger.h"
#include <format>
#include <functional>
#include <thread>

using namespace std;

void logSomeMessages(int id, Logger &logger){
  for(int i {0}; i < 10; i++){
    logger.log(format("Log entry {} from thread {}", i, id));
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
}
