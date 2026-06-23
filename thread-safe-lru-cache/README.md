# Thread-Safe LRU Cache

## Problem

Implement an LRU (Least Recently Used) cache with `get` and `put` operations safe for concurrent access from multiple threads.

## Solution

Classic LRU structure protected by a single mutex:

- **`list<pair<int,int>>`** — doubly-linked list ordered by recency (front = most recent)
- **`unordered_map<int, list<...>::iterator>`** — O(1) lookup to list position
- **`list::splice`** — move a node to the front without reallocation

All `get` and `put` operations take `lock_guard<mutex>`. On capacity overflow, evict the tail (`dll.back()`).

## C++ highlights to remember

- **`list::splice(dest, source, it)`** — O(1) move of a list node; key to efficient LRU "touch" operations.
- **`unordered_map` of iterators** — iterators remain valid after `splice` (unlike vector reallocation).
- **Single global mutex** — correct but limits concurrency; acceptable for moderate contention.
- **Eviction on `put`** — check capacity before insert; remove LRU entry from both list and map.

## Build & run

```bash
g++ -std=c++17 -pthread -o app threadSafeLruCache.cpp && ./app
```
