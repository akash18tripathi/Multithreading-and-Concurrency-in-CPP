# Concurrent DFS (Work Stealing)

## Problem

Traverse a large graph using **parallel depth-first search**. Multiple threads should share the workload efficiently without redundant visits.

## Solution

Each thread maintains a **local stack** of nodes to explore:

1. Pop from own stack (no lock — hot path)
2. If empty, **steal** from another thread's stack under a global `stealMtx`
3. For each neighbor, use **`atomic_bool::compare_exchange_strong`** to claim unvisited nodes lock-free
4. Push newly claimed neighbors onto the local stack

One thread seeds the start node; all threads run `dfsWorker` until no work remains.

## C++ highlights to remember

- **`atomic_bool` + `compare_exchange_strong(expected, true)`** — only one thread succeeds in marking a node visited; losers skip the push.
- **Work stealing** — when a thread's stack is empty, steal from others to balance load; steal path uses a mutex (rare).
- **Per-thread local stacks** — most operations are lock-free; contention only on stealing and visited CAS.
- **`vector<atomic_bool> visited`** — size the vector before use; atomics are not default-copyable.
- **DFS vs BFS parallelism** — DFS with work stealing suits deep graphs; BFS often uses concurrent queues.

## Build & run

```bash
g++ -std=c++17 -pthread -o app concurrentDFS.cpp && ./app
```
