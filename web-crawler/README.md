# Multithreaded Web Crawler

## Problem

Build a web crawler that:
- Starts from a seed URL
- Fetches and follows links **in parallel**
- Never visits the same URL twice

## Solution

A pool of worker threads shares:

- **`queue<string> urls`** — pending URLs to crawl
- **`unordered_set<string> visited`** — deduplication set
- **`activeWorkers`** — tracks in-flight crawls for termination detection

Worker loop:
1. Dequeue a URL under lock; skip if already visited; mark visited
2. Fetch links **outside** the lock (simulated with `fetchLinks()`)
3. Re-lock, enqueue unseen links, decrement `activeWorkers`
4. Set `done = true` when `activeWorkers == 0 && urls.empty()`

## C++ highlights to remember

- **Thread-safe visited set** — check-and-insert under mutex before crawling to avoid duplicate work.
- **Work outside the lock** — network I/O (here simulated with `sleep_for`) must not hold the mutex.
- **Termination detection** — `activeWorkers` + empty queue signals no more work in flight.
- **`cv.wait` + `notify_all`** — workers block when idle; producers wake them on new URLs.
- **BFS-style crawl** — queue-based frontier; DFS variant would use a stack.

## Build & run

```bash
g++ -std=c++17 -pthread -o app webCrawler.cpp && ./app
```
