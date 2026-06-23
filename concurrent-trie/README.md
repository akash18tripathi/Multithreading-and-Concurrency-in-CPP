# Concurrent Trie

## Problem

Build a thread-safe trie supporting `insert`, `search`, and `startsWith` while multiple threads insert and query concurrently.

## Solution

**Fine-grained locking per node:** each `TrieNode` owns a `shared_mutex`. During traversal:

- **Insert** — `unique_lock` on each node while creating or modifying children / `isEndOfWord`
- **Search / startsWith** — `shared_lock` on each node while reading children

Different branches of the trie can be accessed concurrently; contention is limited to nodes on the same path.

## C++ highlights to remember

- **Lock per node** — finer granularity than a single global trie lock; paths that don't share prefixes proceed in parallel.
- **`shared_lock` for reads, `unique_lock` for writes** — standard reader-writer pattern at each node.
- **Lock ordering along a path** — hold one node's lock at a time during traversal; release before moving to the child to avoid holding multiple node locks unnecessarily.
- **Memory management** — nodes are heap-allocated with raw pointers; production code would use `unique_ptr` or a node pool.

## Build & run

```bash
g++ -std=c++17 -pthread -o app concurrentTrie.cpp && ./app
```
