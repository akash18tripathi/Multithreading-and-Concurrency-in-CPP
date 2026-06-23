# Concurrent Task Scheduler

## Problem

Build a scheduler where:
- Tasks have a **future execution time**
- Workers execute tasks at the correct time
- Multiple worker threads process the schedule concurrently

## Solution

A **min-heap priority queue** (`priority_queue` with custom comparator) orders tasks by `executionTime`. Workers:

1. Wait until the queue is non-empty or shutdown is requested
2. Peek the top task; if its time is in the future, **`cv.wait_until(lock, executionTime)`**
3. Once due, pop and execute the task outside the lock

`schedule()` pushes a new task and notifies all workers.

## C++ highlights to remember

- **`priority_queue` with custom comparator** — `return a.executionTime > b.executionTime` makes it a min-heap (earliest task on top).
- **`chrono::steady_clock`** — monotonic clock for scheduling; never use `system_clock` for delays.
- **`cv.wait_until(lock, time_point)`** — efficient timed wait instead of polling.
- **`chrono::steady_clock::now() + chrono::seconds(i)`** — express relative delays.
- **Re-check after timed wait** — another thread may have popped the task; loop and re-evaluate.

## Build & run

```bash
g++ -std=c++17 -pthread -o app taskScheduler.cpp && ./app
```
