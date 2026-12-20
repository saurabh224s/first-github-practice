# CacheCraft — Explanation from Beginner to Advanced

## 1. What is a cache?
A cache keeps recently useful data in fast memory so a program can reuse it instead of recomputing or reloading it. CacheCraft maps a string key to a string value.

## 2. Why limit capacity?
Memory is finite. A capacity limit prevents the cache from growing without bound. When full, CacheCraft removes the least recently used (LRU) entry: the key that has gone longest without a successful read or update.

## 3. How LRU works
Imagine the recency list as a queue. The front is most recently used and the back is least recently used. GET and updating SET move a key to the front. A new SET at capacity removes the back key. A linked list plus a hash map makes these moves average O(1).

## 4. Understanding the C++ types
- `std::unordered_map` stores fast key lookup.
- `std::list` stores ordering while keeping iterators stable.
- `std::optional` represents a value that may be absent, and an expiry time that may not exist.
- `std::chrono::steady_clock` measures elapsed time safely for TTL.
- `std::lock_guard` locks a mutex and releases it automatically at scope exit (RAII).

## 5. TTL (time to live)
An entry with a TTL has an expiry deadline. It is considered expired when current monotonic time is greater than or equal to that deadline. The cache checks expiry lazily when entries are accessed or when SIZE/SET cleans up the store. Tests inject a controllable clock instead of sleeping, making boundary tests fast and repeatable.

## 6. Thread safety
The map and list form one shared invariant. A single mutex protects both. Locking only the map would still allow the recency list to race, so each public operation uses the same lock. This simple design is correct and understandable, though it can limit throughput under heavy contention.

## 7. Build and test concepts
CMake configures a C++20 library, a CLI executable, and a CTest target. Warnings are enabled and treated as errors by default. Tests use explicit runtime checks rather than `assert`, so checks remain active in Release builds.

## 8. Advanced extensions
Possible next steps include a background expiry index, sharded locks, metrics (hit/miss/eviction counts), typed values, persistence, and benchmark comparisons. Each extension should preserve the map/list invariant and be tested under concurrent access.
