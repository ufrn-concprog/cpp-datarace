# Data Race in a C++ Concurrent Program

[![C++](https://img.shields.io/badge/C++-11%2B-green?logo=c%2B%2B)](https://en.cppreference.com/w/cpp/11)
![Build](https://img.shields.io/badge/build-manual-lightgrey)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

## 📃 Description

This repository contains a compact C++ program that demonstrates a data race in multithreaded code. It creates a shared global integer named `counter` and starts two worker threads, each one incrementing that same counter 100,000 times by calling the `work()` function. This operation is done without using a mutex, an atomic variable, or any other synchronization mechanism.

```cpp
int counter = 0;

void work() { 
    for (int i = 0; i < 100000; ++i) {
        ++counter;
    }
}
```

If the increments could be performed without interference, the final counter would be `200000`. In practice, concurrent updates can overwrite one another, so the displayed result may be lower.

In C++, unsynchronized concurrent reads and writes to a non-atomic variable constitute a data race, which the language defines as an undefined behavior. Consequently, there is no guarantee of any particular final value or output.

## 📂 Repository Structure

```text
cpp-datarace/
└── doc/                          # HTML documentation
└── Doxyfile                      # Doxygen configuration file
└── LICENSE
└── race.cpp                      # Single source code
└── README.md
```

## Getting started

### Requirements

- A C++ compiler with at least C++11 support.
- To check for races, a compiler and runtime that support ThreadSanitizer.

### Compiling and Running

Compile the program with a C++11-compatible compiler and thread support:

```sh
g++ -Wall -std=c++11 race.cpp -o race
```

Run the resulting executable:

```sh
./race
```

### Output Example

The counter value and execution time vary between runs. For example:

```text
counter = 103334 (expected 200000)
execution time = 0.558792 milliseconds
```

This is only an illustrative example. Because the program has a data race, the counter is not guaranteed to be less than 200,000 or to have any specific value.

## Detecting Data Races with ThreadSanitizer

**[ThreadSanitizer (TSan)](https://github.com/google/sanitizers/wiki/ThreadSanitizerCppManual)** is a runtime detector that can report unsynchronized memory accesses while the program runs.

Build the program with sanitizer instrumentation:

```sh
g++ -Wall -std=c++11 -fsanitize=thread race.cpp -o race-tsan
```

Run the instrumented executable:

```sh
./race-tsan
```

When running the program, TSan will print a report if it finds a data race, in this case  involving `counter`. Here is an example of a compacted report (the exact report and exit status can vary by toolchain and platforn):

```plain
==================
WARNING: ThreadSanitizer: data race (pid=33934)
  Write of size 4 at 0x000102f5c000 by thread T2:
    #0 work() <null>
    ...

  Previous write of size 4 at 0x000102f5c000 by thread T1:
    #0 work() <null>
    ...

  Location is global 'counter' at 0x000102f5c000

  Thread T2 (tid=20190300, running) created by main thread at:
    #0 pthread_create <null>
    ...

  Thread T1 (tid=20190299, running) created by main thread at:
    #0 pthread_create <null>
    ...

SUMMARY: ThreadSanitizer: data race (race-tsan:arm64+0x100000728) in work()+0x50
==================
counter = 104503 (expected 200000)
execution time = 312.153 milliseconds
ThreadSanitizer: reported 1 warnings
```

TSan requires a compatible compiler and runtime. If the sanitizer is unavailable or cannot run on the system, use a supported toolchain/platform.
