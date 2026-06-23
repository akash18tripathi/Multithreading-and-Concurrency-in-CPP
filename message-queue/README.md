# Thread-Safe Message Queue

## Problem

Build a **bounded blocking queue** supporting:
- Multiple producers and multiple consumers
- Blocking when full (producers wait) or empty (consumers wait)
- Graceful shutdown so consumers exit cleanly

## Solution

A `queue<int>` protected by a mutex with **two condition variables**:

- **`cv_notFull`** — producers wait when `q.size() >= capacity`
- **`cv_notEmpty`** — consumers wait when the queue is empty

On `shutdown()`, set a flag and `notify_all()` both CVs. Consumers return `-1` when shutdown is set and the queue is empty.

## C++ highlights to remember

- **Two condition variables** — one CV per distinct wait condition avoids incorrect wakeups between producer and consumer roles.
- **Bounded buffer** — classic producer–consumer; capacity limits memory and provides backpressure.
- **Shutdown sentinel** — return a sentinel value (`-1`) after shutdown + empty, rather than leaving consumers blocked forever.
- **`ref(mq)`** — pass the queue by reference into thread functions.
- Destructor calls `shutdown()` for RAII-style cleanup.

## Build & run

```bash
g++ -std=c++17 -pthread -o app messageQueue.cpp && ./app
```
