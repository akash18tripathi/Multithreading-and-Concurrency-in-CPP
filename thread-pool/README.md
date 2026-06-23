# Custom Thread Pool

## Problem

Build a thread pool that:
- Maintains a **fixed number of worker threads**
- Accepts tasks via a **shared queue**
- Workers continuously dequeue and execute tasks
- Supports **graceful shutdown** via the destructor

## Solution

Workers loop forever, waiting on a condition variable until tasks arrive or `stop` is set:

1. **`cv.wait`** until `!tasks.empty() || stop`
2. If `stop && tasks.empty()`, exit the worker loop
3. Pop a task, **release the lock**, then execute (work happens outside the lock)
4. Destructor sets `stop = true`, notifies all workers, and **joins** each thread

Tasks are stored as `std::function<void()>` and submitted via `addTasks()`.

## C++ highlights to remember

- **Execute work outside the lock** — holding the mutex during task execution serializes all workers.
- **`thread(&Class::method, this)`** — spawn a member function as a worker; pass `this` explicitly.
- **`std::move(task)`** — transfer ownership into the queue; avoids copying non-copyable lambdas.
- **`cv.notify_one()`** on enqueue — wake one idle worker; `notify_all()` on shutdown.
- **Template alternative** — `template<typename F> void addTask(F&& task)` with perfect forwarding is more flexible than `function<void()>`.

## Build & run

```bash
g++ -std=c++17 -pthread -o app threadPool.cpp && ./app
```
