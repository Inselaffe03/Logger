#include "Logger.h"
#include <format>
#include <functional>
#include <iostream>
#include <ostream>
#include <syncstream>
#include <thread>
#include "logger/Logger.h"

#include "output/logreader.h"
//#include "logger/stringpool.h"

using namespace std;

void logSomeMessages() {
    // Register with the logger and provide a callback
    int id = REGISTER();

    for (int i{0}; i < 5; i++) {
        this_thread::sleep_for(chrono::milliseconds{200});
        LOG(format("    TESTTTTTTTTTTTTTTTTT    Message from task from ID {}", id), "PRE-PAUSE");
    }

    // One thread pauses the logger
    PAUSE();
    this_thread::sleep_for(chrono::seconds(10));

    for (int i{0}; i < 5; i++) {
        this_thread::sleep_for(chrono::milliseconds{200});
        // This message should not be logged
        LOG(format("This should not appear from task from ID {}", id), "DURING-PAUSE");
    }
    // One thread resumes the logger
    RESUME()
    this_thread::sleep_for(chrono::seconds(10));

    for (int i{0}; i < 5; i++) {
        this_thread::sleep_for(chrono::milliseconds{200});
        vLOG(format("Message from task from ID {}", id), "POST-RESUME");
    }
}

void logSomeMessages2() {
    // Register with the logger and provide a callback
    int id = REGISTER();

    for (int i{0}; i < 5; i++) {
        this_thread::sleep_for(chrono::milliseconds{200});
        LOG(format("Message from task from ID {}", id), "PRE-PAUSE");
    }

    this_thread::sleep_for(chrono::seconds(10));
    // One thread pauses the logger
    if (id%2 == 0)
        PAUSE(id);

    for (int i{0}; i < 5; i++) {
        this_thread::sleep_for(chrono::milliseconds{200});
        // This message should not be logged
        LOG(format("This should not appear from task from ID {}", id), "DURING-PAUSE");
    }
    // One thread resumes the logger
    if (id%2 == 0)
        RESUME(id)

    this_thread::sleep_for(chrono::milliseconds{500}); // wait for resume notification

    for (int i{0}; i < 5; i++) {
        this_thread::sleep_for(chrono::milliseconds{200});
        LOG(format("Message from task from ID {}", id), "POST-RESUME");
    }
}


int main(int const argc, char *argv[]) {
    int numThreads = 0;
    if (argc == 1) {
        numThreads = 2; //default to 2
    } else if (argc > 2) {
        cout << "Invalid number of arguments. An integer is required to set the number of threads." << endl;
        return 1;
    } else {
        try {
            numThreads = std::stoi(argv[1]);
        } catch (...) {
            cout << "Invalid argument. Expected Int as number of threads" << endl;
            return 1;
        }
        if (numThreads <= 0) {
            cout << "Provided number of threads must be 1 or greater" << endl;
            return 1;
        }
    }
    REGISTER();
    LOG("main is logging", "Main is logging");
    vLOG("main is logging", "Main is logging");

    vector<thread> threads1;
    for (int i{0}; i < numThreads; i++) {
        threads1.emplace_back(logSomeMessages);
    }
    for (auto &t: threads1) {
        t.join();
    }
    threads1.clear();
/*    for (int i{0}; i < numThreads; i++) {
        threads1.emplace_back(logSomeMessages2);
    }
    for (auto &t: threads1) {
        t.join();
    }*/

    //const LogReader reader("log.txt");
    //auto res =  reader.printFile();

    cout << "Main finished" << endl;
}
