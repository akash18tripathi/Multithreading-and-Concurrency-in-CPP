# Reader-Writer Lock

## Problem

Multiple **readers** should access shared data concurrently, but **writers** need exclusive access. Implement a custom reader-writer lock that allows concurrent reads while serializing writes.

## Solution

Track state with three variables under one mutex:

| State | Meaning |
|-------|---------|
| `activeReaders` | Readers currently holding the lock |
| `waitingWriters` | Writers queued, blocking new readers |
| `writerActive` | A writer currently holds the lock |

- **readLock** — wait until no active writer and no waiting writers (writer preference), then increment `activeReaders`.
- **writeLock** — increment `waitingWriters`, wait until no readers and no writer, then set `writerActive`.
- **Unlock paths** — decrement counters and `notify_all()` so blocked threads re-evaluate.

## C++ highlights to remember

- **Reader preference vs writer preference** — this implementation favors writers (`waitingWriters` blocks new readers) to prevent writer starvation.
- **`cv.wait(lock, predicate)`** — re-check conditions after every wakeup.
- **`notify_all()`** — needed when multiple thread types (readers and writers) may need to proceed.
- C++17 also provides **`std::shared_mutex`** — `shared_lock` for readers, `unique_lock` for writers — use it when you don't need custom fairness.

## Build & run

```bash
g++ -std=c++17 -pthread -o app readerWriterLock.cpp && ./app
```
