# Thread-Safe Counter

## Problem

Implement a shared counter incremented by **10 threads**, each performing **1000 increments**. The final value must be exactly **10,000** — no lost updates from race conditions.

## Solution

A single global `std::atomic<int>` counter is incremented via `fetch_add(1)` inside each thread's loop. Atomics guarantee each increment is indivisible without explicit locking.

```
10 threads × 1000 increments = 10,000 (always)
```

## C++ highlights to remember

- **`std::atomic<int>`** — lock-free arithmetic on primitive types; use for simple shared counters and flags.
- **`fetch_add(1)`** — atomic read-modify-write; returns the previous value if you need it.
- **`std::thread` + `emplace_back`** — spawn threads from a `vector<thread>`; always **`join()`** before reading the final counter.
- **Race condition** — without atomics or a mutex, `counter++` is not atomic (load → add → store) and updates can be lost.

## Build & run

```bash
g++ -std=c++17 -pthread -o app safeCounter.cpp && ./app
```
