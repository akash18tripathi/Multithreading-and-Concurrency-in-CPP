# Request Counter Per IP (Rolling Window)

## Problem

Track request counts **per IP address** over a sliding time window (e.g., last 5 seconds). Support concurrent increments and queries from multiple threads.

## Solution

Two-level structure:

1. **`RequestCounter`** — `unordered_map<string, shared_ptr<RollingCounter>>` guarded by `mapMtx`. Creates a counter lazily on first request from an IP.
2. **`RollingCounter`** — fixed-size circular buffer of time buckets. Each bucket covers `bucketDuration` ms. `increment()` locks and bumps the current bucket; `getCount()` sums all buckets.

**Lock splitting:** the map lock is held only to find/create the per-IP counter; increment then uses the counter's own mutex — different IPs rarely contend.

## C++ highlights to remember

- **Rolling window with buckets** — `index = (elapsed_ms / bucketDuration) % numBuckets`; fixed memory, approximate window.
- **`shared_ptr<RollingCounter>`** — safe to use counter outside the map lock after lookup.
- **Two-level locking** — coarse map lock + fine per-IP lock reduces contention.
- **`chrono::steady_clock`** — use for elapsed time calculations (immune to clock adjustments).

## Build & run

```bash
g++ -std=c++17 -pthread -o app requestCounterPerIP.cpp && ./app
```
