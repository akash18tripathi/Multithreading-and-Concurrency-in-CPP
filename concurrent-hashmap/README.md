# Concurrent Hash Map

## Problem

Implement a thread-safe hash map supporting `put`, `get`, and `remove` with high concurrency — multiple threads should not block each other when accessing different keys.

## Solution

**Sharding (striping):** split the map into `blocks` independent buckets. Key `k` maps to `buckets[k % blocks]`. Each bucket has its own `unordered_map` and `shared_mutex`:

- **`put` / `remove`** — `unique_lock<shared_mutex>` (exclusive)
- **`get`** — `shared_lock<shared_mutex>` (concurrent reads within a bucket)

Threads accessing different buckets never contend on the same lock.

## C++ highlights to remember

- **`std::shared_mutex`** — multiple shared locks (readers) OR one exclusive lock (writer).
- **`shared_lock` / `unique_lock<shared_mutex>`** — reader and writer lock types for shared mutexes.
- **Sharding reduces contention** — trade-off: more buckets = less contention but more memory; hash distribution matters.
- **Per-bucket locking** — simpler than one global lock; more scalable than fine-grained per-entry locks for hash maps.

## Build & run

```bash
g++ -std=c++17 -pthread -o app concurrentHashmap.cpp && ./app
```
