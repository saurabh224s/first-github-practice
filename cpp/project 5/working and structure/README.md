# CacheCraft — Working and Structure

## Architecture
```text
CLI (main.cpp)
  | parses SET / GET / DEL / SIZE / EXIT
  v
Cache public API (cache.hpp)
  | validates inputs and serializes operations with std::mutex
  v
Cache implementation (cache.cpp)
  | unordered_map: key -> value, expiry, list iterator
  | doubly linked list: most-recent at front, least-recent at back
  v
steady_clock (production) or injected clock (tests)
```

## Core data structures
- `std::unordered_map` gives average O(1) key lookup.
- `std::list` stores recency order and supports O(1) iterator splicing.
- Each map entry stores its corresponding list iterator, avoiding a linear scan on get/update.
- `std::optional<TimePoint>` distinguishes permanent entries from entries with a deadline.
- `std::mutex` protects the map and list as one invariant-preserving unit.

## Operation flow
1. SET validates key and TTL, locks the cache, purges expired entries, and updates an existing key or evicts the list tail before inserting at the head.
2. GET locks, rejects missing/expired entries, then moves a live entry to the head.
3. DEL removes the list node and map record together.
4. SIZE purges expired records before reporting the count.

## Complexity
- GET, SET, DEL: average O(1), excluding lazy expiry cleanup.
- SIZE and expiry cleanup: O(n) in the current implementation.
- Memory: O(capacity).

## Correctness invariants
Every map entry has exactly one list node; every list node has a matching map entry. The list head is most recently used. All access to both structures occurs while holding the same mutex. TTL uses a monotonic clock, avoiding wall-clock jumps.
