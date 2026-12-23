# C++ Project 60 — ByteMaxHeap

## Summary
ByteMaxHeap is a bounded C++20 max-priority queue for unsigned bytes. It returns the greatest value first, rejects insertion when full, and leaves output arguments unchanged when peek/pop fail. It uses only the C++ standard library.

## Architecture and working structure
A reserved vector stores the heap in array form. Standard heap algorithms maintain the max-heap invariant: each parent is greater than or equal to its children. The root is the maximum. push_heap restores order after insertion; pop_heap moves the maximum to the end before removal.

For zero-based index i, children are 2i+1 and 2i+2. Push/pop are O(log n), peek and state queries are O(1), and storage is O(capacity).

## Beginner-to-advanced explanation
A priority queue selects by priority rather than insertion order. Here the byte value is its priority. A max-heap keeps the largest value at the root without sorting the entire collection. The vector is reserved once and logical size is bounded. Empty/full states are explicit; failed reads do not overwrite the caller's output.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake (GCC, Clang, MSVC and CMake are free tools).
2. Open a terminal in cpp/project 60.
3. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
4. Build: cmake --build build --config Release
5. Test: ctest --test-dir build --output-on-failure -C Release
6. Run: ./build/byte_max_heap_demo (Windows: build\Release\byte_max_heap_demo.exe).

## Expected demonstration
    descending: 40 30 20 10
    size=0 capacity=8

## Scope and verification
This is a single-threaded bounded byte heap, not a concurrent queue. Zero capacity throws `std::invalid_argument`.

GitHub Actions run #1 (`51451223572`, workflow commit `906eb4b3709c7e6940e693b7d73ba68183362ebd`) completed successfully on 2026-12-23. The `build-test` job passed Release CMake configuration, strict-warning compilation, regression tests, demonstration execution, and job completion. This is hosted CI evidence; no separate local run is claimed. Project 60 is complete.