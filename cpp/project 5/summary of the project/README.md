# CacheCraft — Project 5

## Summary
CacheCraft is a local C++20 in-memory key/value cache with a fixed capacity, least-recently-used (LRU) eviction, optional time-to-live (TTL), and a small interactive command-line interface.

## Features
- Store and update string values by non-empty string keys.
- Retrieve values and refresh their recency.
- Delete entries and inspect current size/capacity.
- Evict the least recently used entry when capacity is full.
- Expire TTL entries using a monotonic clock.
- Protect operations with a mutex for safe concurrent access.
- Inject a clock in tests so expiration behavior is deterministic.

## Commands
- `SET key value` — insert or replace a value; values may contain spaces.
- `GET key` — print a value or `(missing)`.
- `DEL key` — remove a key.
- `SIZE` — print live entries and configured capacity.
- `EXIT` — quit.

Start with `cachecraft --capacity 3` to choose a capacity. The default is 128.

## Scope and limitations
This is an in-memory cache: contents disappear when the process exits. The CLI exposes non-expiring entries; TTL is available through the C++ library API. Expired entries are removed lazily during operations that inspect or modify the cache. The implementation favors clarity and predictable behavior over high-throughput sharding or background cleanup.

## Dependencies
C++20 compiler and CMake 3.20+. No third-party runtime libraries.
