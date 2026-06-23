# Rate Limiter (Token Bucket)

## Problem

Design a rate limiter that:
- Allows at most **N requests per second**
- Works correctly when **multiple threads** call it concurrently

## Solution

**Token bucket algorithm:**

- Bucket holds at most `maxTokens` tokens, refilled at `refillRate` tokens/second
- On `allowRequest()`: lock, call `refill()`, consume one token if available
- `refill()` computes elapsed time since `lastRefilled` and adds proportional tokens (capped at `maxTokens`)

All state (`availableTokens`, `lastRefilled`) is guarded by one mutex.

## C++ highlights to remember

- **`chrono::steady_clock::now()`** — monotonic timestamp for refill calculations.
- **`chrono::duration<double>`** — fractional seconds for precise token math.
- **Token bucket vs leaky bucket** — token bucket allows bursts up to bucket size; leaky bucket smooths output rate.
- **Mutex around entire check-and-decrement** — refill + consume must be atomic as a unit.
- **Per-process vs shared limiter** — demo creates one limiter per thread; production uses one shared instance.

## Build & run

```bash
g++ -std=c++17 -pthread -o app rateLimiter.cpp && ./app
```
