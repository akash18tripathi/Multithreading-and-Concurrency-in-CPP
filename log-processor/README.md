# Multi-Threaded Log Processor

## Problem

Design a log processor that:
- Accepts log entries from producers via `submitLog()`
- Processes logs concurrently with a pool of worker threads
- Shuts down gracefully, draining or abandoning remaining work safely

## Solution

Same producer–consumer pattern as a thread pool, specialized for string logs:

- A `queue<string>` with mutex + condition variable
- Workers block on `cv.wait` until logs arrive or `stop` is true
- Log processing (printing) happens **outside** the lock
- `shutdown()` sets `atomic<bool> stop`, notifies all workers, and joins threads
- Destructor delegates to `shutdown()` for RAII cleanup

## C++ highlights to remember

- **`atomic<bool> stop`** — shutdown flag readable without holding the queue mutex (set in `shutdown()` before joining).
- **`move(logQueue.front())`** — avoid copying large strings when dequeuing.
- **`lock_guard` vs `unique_lock`** — use `unique_lock` when calling `cv.wait`; `lock_guard` for short critical sections like `push`.
- **Pattern** — thread pool + bounded/unbounded queue is the backbone of most async processing systems.

## Build & run

```bash
g++ -std=c++17 -pthread -o app logProcessor.cpp && ./app
```
