# Concurrent LRU Cache (Sharded)

## Problem

Improve LRU cache throughput under heavy multi-threaded load. A single mutex on every `get`/`put` becomes a bottleneck.

## Solution

**Shard the cache** into `numShards` independent `LRUCache` instances, each with its own mutex and `capacity / numShards` slots:

```
shard = key % numShards
```

Threads hitting different shards proceed without blocking each other.

**Trade-off:** this is **not a true global LRU** — eviction happens per shard independently, so a hot key in shard 0 does not displace a cold key in shard 1. Acceptable when approximate LRU is fine.

**Advanced approach** (described in source comments): decouple storage from recency tracking using an access queue + background eviction thread with per-key versioning for approximate LRU at higher scale.

## C++ highlights to remember

- **Sharding pattern** — `key % numShards` is the standard way to partition concurrent data structures.
- **Per-shard capacity** — `totalCapacity / numShards`; total entries can slightly exceed capacity due to independent eviction.
- **Contention vs correctness** — more shards = less locking, weaker global LRU guarantees.
- **`list::splice`** — same O(1) recency update as the single-lock version.

## Build & run

```bash
g++ -std=c++17 -pthread -o app concurrentLruCache.cpp && ./app
```
