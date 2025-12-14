#include <chrono>
#include <iostream>
#include "logger/Logger.h"
using clock_t2 = std::chrono::steady_clock;

// Verhindert Wegoptimieren
#define NOLOG(msg, tag) asm volatile("" ::: "memory")

template <typename LogFunc>
long long runBenchmark(LogFunc logFunc, int iterations) {
    auto start = clock_t2::now();

    for (int i = 0; i < iterations; ++i) {
        logFunc();
    }

    auto end = clock_t2::now();

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
}

int main() {
    constexpr int iterations = 1000000;

    int id = REGISTER();
    (void)id;

    // -------- Warmup --------
  /*  for (int i = 0; i < 100'000; ++i) {
        LOG("warmup", "WARMUP");
    }
*/
    volatile std::uint64_t sink = 0; // verhindert Optimierung

    // -------- Benchmark A: mit Logger --------
    auto withLogger = runBenchmark([&]() {
        // --- identische Berechnung ---
        sink += (sink << 1) ^ 0x9e3779b97f4a7c15ULL;

        LOG("benchmark message", "BENCH");
    }, iterations);

    // -------- Benchmark B: ohne Logger --------
    auto withoutLogger = runBenchmark([&]() {
        // --- identische Berechnung ---
        sink += (sink << 1) ^ 0x9e3779b97f4a7c15ULL;

        NOLOG("benchmark message", "BENCH");
    }, iterations);

    double with_ns    = static_cast<double>(withLogger) / iterations;
    double without_ns = static_cast<double>(withoutLogger) / iterations;

    std::cout << "Singlethread A/B Benchmark\n";
    std::cout << "Iterations        : " << iterations << "\n";
    std::cout << "With LOG()        : " << with_ns << " ns\n";
    std::cout << "Without LOG()     : " << without_ns << " ns\n";
    std::cout << "Logger overhead   : " << (with_ns - without_ns) << " ns\n";

    // verhindert komplettes Wegoptimieren
    std::cout << "Sink: " << sink << "\n";

    return 0;
}