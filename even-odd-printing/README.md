# Print Even and Odd Numbers Using Two Threads

## Problem

Two threads must print integers **1 through N in strict order** — one thread handles odd numbers, the other handles even numbers. Output must appear as `1 2 3 4 5 ...` with no interleaving or skips.

## Solution

A shared `counter` and `condition_variable` coordinate the two threads:

- The **odd thread** waits until `counter % 2 != 0`, prints, increments, and notifies.
- The **even thread** waits until `counter % 2 == 0`, prints, increments, and notifies.
- Both exit when `counter > N`.

The mutex protects the counter; `cv.wait` re-checks the predicate after waking to avoid spurious wakeups.

## C++ highlights to remember

- **`std::condition_variable::wait(lock, predicate)`** — blocks until the predicate is true; always use a predicate lambda, not a bare `wait`.
- **`cv.notify_one()`** — wake one waiting thread after changing shared state.
- **`unique_lock<mutex>`** — required by condition variables (unlike `lock_guard`, it can be unlocked during `wait`).
- **Turn-taking pattern** — classic interview problem for mutex + CV coordination between exactly two roles.

## Build & run

```bash
g++ -std=c++17 -pthread -o app evenOdds.cpp && ./app
```
