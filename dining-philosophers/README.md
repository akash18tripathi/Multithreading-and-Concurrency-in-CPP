# Dining Philosophers Problem

## Problem

Five philosophers sit around a table with five forks. Each philosopher alternates between **thinking** and **eating**, but eating requires **both adjacent forks**. Design a solution that avoids **deadlock** and **starvation**.

## Solution

Use **`std::scoped_lock`** to acquire both fork mutexes atomically in a single call:

```cpp
scoped_lock lock(forks[(i+1) % N], forks[i]);
```

`scoped_lock` uses deadlock-avoidance internally (C++17) — it locks multiple mutexes without a fixed global ordering risk from manual two-step locking.

**Alternative strategies** (noted in source):
- **Odd/even ordering** — odd philosophers pick left fork first, even pick right first.
- **Semaphore limit** — allow at most N−1 philosophers to attempt eating, guaranteeing at least one can always proceed.

## C++ highlights to remember

- **`std::scoped_lock(mtx1, mtx2, ...)`** — acquires all mutexes atomically; preferred over nested `lock_guard` for multiple locks.
- **Circular wait** — classic deadlock cause when each philosopher holds one fork and waits for the next.
- **`this_thread::sleep_for(chrono::milliseconds(n))`** — simulate work without busy-waiting.
- Deadlock requires: mutual exclusion, hold-and-wait, no preemption, circular wait — break any one condition to prevent it.

## Build & run

```bash
g++ -std=c++17 -pthread -o app diningPhilosopher.cpp && ./app
```
