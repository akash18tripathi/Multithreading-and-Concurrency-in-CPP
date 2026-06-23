# Parallel File Processor

## Problem

Given a large file with many lines, process it in parallel (e.g., word count) and return a single aggregated result.

## Solution

**Divide-and-conquer with local aggregation:**

1. Main thread reads the file line-by-line into a shared `queue<string>`
2. Worker threads dequeue lines, tokenize with `stringstream`, and build a **local** `unordered_map<string, int>`
3. After all lines are consumed, join workers and **merge** local maps into one result

No lock is needed during word counting — each worker owns its local map. Only the line queue requires synchronization.

## C++ highlights to remember

- **Local aggregation, global merge** — avoids locking on every word increment; merge is O(total unique words).
- **`std::ref(localMaps[i])`** — pass a reference into `std::thread` (threads copy arguments by default).
- **`ifstream` + `getline`** — standard file reading; main thread acts as producer.
- **`stringstream` + `operator>>`** — tokenize a line into words.
- **Structured bindings** — `for (auto [word, count] : localMaps[i])` for map iteration (C++17).

## Build & run

```bash
g++ -std=c++17 -pthread -o app paralellFileProcess.cpp && ./app
```

The demo reads `../thread-safe-lru-cache/threadSafeLruCache.cpp` as sample input.
