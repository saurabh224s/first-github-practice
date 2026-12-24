# C++ Project 62 — ByteHeapSort

## Summary
ByteHeapSort is a dependency-free C++20 in-place heap-sort library for unsigned bytes. It supports ascending and descending output and exposes a small reusable vector-based API.

## Architecture and working structure
The library selects a comparator from the requested order, builds a binary heap with `std::make_heap`, then repeatedly extracts the heap root with `std::sort_heap`. The input vector is rearranged in place; no second array is allocated.

## Beginner-to-advanced explanation
A heap is a complete binary tree stored in an array. For zero-based index `i`, its children are `2*i+1` and `2*i+2`. A max-heap places the largest value at the root; a min-heap places the smallest there. Heap sort first establishes the heap invariant and then moves the root into its final sorted position repeatedly.

Ascending order uses the standard less-than comparator and a max-heap. Descending order uses greater-than and a min-heap. Duplicate and full-range byte values are supported.

## Complexity
- Time: O(n log n) in best, average, and worst cases.
- Auxiliary storage: O(1) beyond the supplied vector (the standard heap algorithms rearrange elements in place).
- Stability: not stable; equal elements may change relative order.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 62`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run: `./build/byte_heap_sort_demo` (Windows: `build\\Release\\byte_heap_sort_demo.exe`).

## Expected demonstration
```text
ascending: 1 2 2 5 7 9
descending: 9 7 5 2 2 1
```

## Scope
The API sorts `std::vector<std::uint8_t>` in place. It does not provide a stable sort or a generic iterator interface.
