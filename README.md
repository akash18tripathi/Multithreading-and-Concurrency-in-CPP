# Multithreading, Concurrency Concepts & Hands-On

A collection of C++ concurrency problems with working solutions. Each folder contains one problem, its implementation, and a README with the problem statement, solution walkthrough, and C++ primitives to remember.

## How to use

Each problem lives in its own directory:

```
<problem-folder>/
├── README.md      # Problem, solution, and C++ highlights
└── <source>.cpp   # Runnable implementation
```

Compile and run from any problem folder:

```bash
g++ -std=c++17 -pthread -o app <source>.cpp && ./app
```

On macOS/Linux, `-pthread` links the threading library. C++17 is required for features like `scoped_lock` and structured bindings.

## Problems

### Fundamentals

| Folder | Topic |
|--------|-------|
| [safe-counter](safe-counter/) | Atomic operations and race conditions |
| [even-odd-printing](even-odd-printing/) | Thread coordination with mutex + condition variable |
| [dining-philosophers](dining-philosophers/) | Deadlock prevention with ordered locking |

### Synchronization primitives

| Folder | Topic |
|--------|-------|
| [reader-writer-lock](reader-writer-lock/) | Custom readers-writers lock |
| [message-queue](message-queue/) | Bounded blocking queue (producer–consumer) |

### Thread pools & task execution

| Folder | Topic |
|--------|-------|
| [thread-pool](thread-pool/) | Fixed worker pool with task queue and graceful shutdown |
| [log-processor](log-processor/) | Multi-threaded log ingestion and processing |
| [task-scheduler](task-scheduler/) | Delayed task execution with priority queue |

### Concurrent data structures

| Folder | Topic |
|--------|-------|
| [concurrent-hashmap](concurrent-hashmap/) | Sharded hash map with `shared_mutex` per bucket |
| [concurrent-trie](concurrent-trie/) | Fine-grained locking trie |
| [thread-safe-lru-cache](thread-safe-lru-cache/) | Mutex-protected LRU cache |
| [concurrent-lru-cache](concurrent-lru-cache/) | Sharded LRU for higher concurrency |

### Systems & algorithms

| Folder | Topic |
|--------|-------|
| [rate-limiter](rate-limiter/) | Token bucket rate limiter |
| [request-counter-per-ip](request-counter-per-ip/) | Per-IP rolling window request counter |
| [web-crawler](web-crawler/) | Parallel URL crawler with deduplication |
| [parallel-file-processor](parallel-file-processor/) | Parallel word-count with local aggregation |
| [concurrent-dfs](concurrent-dfs/) | Parallel graph DFS with work stealing |

## C++ concurrency cheat sheet

| Primitive | When to use |
|-----------|-------------|
| `std::atomic<T>` | Lock-free counters, flags, CAS on simple state |
| `std::mutex` + `std::lock_guard` | Exclusive access to shared data |
| `std::unique_lock` + `std::condition_variable` | Blocking until a condition is true; timed waits |
| `std::shared_mutex` | Many readers, few writers (hash buckets, trie nodes) |
| `std::scoped_lock` | Acquire multiple mutexes atomically (deadlock avoidance) |
| `std::thread` + `join()` | Spawn workers; always join or detach |
| `std::ref()` | Pass references into `std::thread` constructors |

## Suggested reading order

1. **safe-counter** → **even-odd-printing** — build intuition for races and signaling
2. **thread-pool** → **message-queue** → **log-processor** — classic producer–consumer patterns
3. **reader-writer-lock** → **concurrent-hashmap** → **concurrent-trie** — reader/writer concurrency
4. **rate-limiter** → **request-counter-per-ip** — time-based systems design
5. **web-crawler** → **parallel-file-processor** → **concurrent-dfs** — parallel algorithms at scale
