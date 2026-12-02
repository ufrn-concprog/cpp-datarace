/**
 * @file    race.cpp
 * @brief   Demonstration of a data race condition in multithreaded C++ code.
 * @details This program illustrates a classic data race condition where two threads
 *          concurrently increment a shared global variable without proper synchronization.
 *          The unsynchronized access a shared global counter results in lost updates and an
 *          incorrect final value.
 * @author  Everton Cavalcante (everton.cavalcante@ufrn.br)
 * @date    December 1, 2026
 */

#include <chrono>
using std::chrono::duration;
using std::chrono::steady_clock;

#include <iostream>
using std::cout;
using std::endl;

#include <thread>
using std::thread;

/** 
 * @brief   Global counter variable shared between threads without synchronization.
 * @details This variable is accessed by multiple threads simultaneously in the @ref work()
 *          function without any synchronization mechanism (mutex, atomic, etc.).
 *          This creates a data race condition where concurrent reads and writes can lead
 *          to lost updates and unpredictable results.
 * @note    Expected final value: 200,000 (100,000 increments × 2 threads)
 * @note    Actual value: typically less than 200,000 due to race conditions
 */
int counter = 0;

/**
 * @brief   Worker function executed by multiple threads.
 * @details This function increments the global @ref counter variable 100,000 times.
 *          When called from multiple threads concurrently without synchronization,
 *          it creates a data race condition.
 */
void work() { 
    for (int i = 0; i < 100000; ++i) {
        ++counter;
    }
}

int main() {
    const auto start = steady_clock::now();
    thread a(work), b(work);
    a.join();
    b.join();
    const auto end = steady_clock::now();
    
    cout << "counter = " << counter << " (expected 200000)" << endl;
    cout << "execution time = " << duration<double, std::milli>(end - start).count()
         << " milliseconds" << endl;
}
