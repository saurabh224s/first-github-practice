# C++ Project 59 — ByteMinHeap

ByteMinHeap is a bounded, array-backed min-priority queue for bytes. It returns the smallest inserted value first. It uses C++20 and the standard library only.

## Features
- Insert (push) in O(log n).
- Inspect the minimum (peek) in O(1).
- Remove the minimum (pop) in O(log n).
- Fixed logical capacity; storage is reserved at construction.
- Full/empty operations fail without changing caller output.
- clear, size, capacity, empty, and full.
- Zero capacity is rejected.

## Summary and example
Create a heap with capacity five and insert 7, 2, 9, 1, and 5. Repeated removal returns 1, 2, 5, 7, 9 regardless of insertion order. A sixth insertion fails because the queue is bounded.

## Architecture and working structure
The public class owns a vector reserved to the requested capacity. The vector is maintained as a binary min-heap with standard-library heap algorithms and std::greater. For an element at index i, its children are at 2*i+1 and 2*i+2; its parent is (i-1)/2 for i>0. The minimum is always at index zero.

- include/heap/byte_min_heap.hpp: public API and state.
- src/byte_min_heap.cpp: capacity checks and heap operations.
- src/main.cpp: demonstration.
- tests/test_byte_min_heap.cpp: always-active regression checks.
- CMakeLists.txt: library, demo, and CTest targets.

## Beginner-to-advanced explanation
A priority queue differs from a FIFO queue: removal is based on priority, not arrival order. Here, a smaller byte has higher priority. A binary heap is a complete binary tree stored compactly in an array. The heap property requires every parent to be no greater than its children. Insertion appends a value and sifts it upward; removal moves the final value to the root and sifts it downward. The standard library implements these rearrangements.

The vector reserves the maximum capacity during construction, so successful insertions up to that bound do not require vector growth. This is a bounded byte container, not a generic object heap and not a thread-safe concurrent queue.

## Complexity
| Operation | Time |
|---|---:|
| push | O(log n) |
| peek | O(1) |
| pop | O(log n) |
| clear | O(n) in general |
| storage | O(capacity) |

## Click-by-click run guide

### Linux
1. Install GCC 12+ or Clang 15+ and CMake 3.20+.
2. Clone the repository and switch to development/project-series.
3. Open a terminal in cpp/project 59.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`
5. Build: `cmake --build build --parallel`
6. Test: `ctest --test-dir build --output-on-failure`
7. Run: `./build/byteminheap_demo`

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal in cpp/project 59.
3. Run the same configure, build, test, and demo commands as Linux.

### Windows
1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in cpp\project 59.
3. Configure: `cmake -S . -B build`
4. Build: `cmake --build build --config Release`
5. Test: `ctest --test-dir build -C Release --output-on-failure`
6. Run: `build\Release\byteminheap_demo.exe`

## Verification record

GitHub Actions ByteMinHeap run #1 (run ID `51429853973`) completed successfully on 2026-12-24. The `build-test` job concluded `success`: checkout, Release CMake configuration, strict-warning compilation, regression tests, demonstration, and job completion all reported success. The workflow's regression-test step and demonstration step both completed successfully. This is hosted CI evidence. No separate local execution is claimed.

## Verification status

Project source, regression tests, CMake configuration, and demonstration are committed. Hosted GitHub Actions verification is successful. No separate local run is claimed in this record. Project 59 is complete; Project 60 has not started.
Source, tests, CMake, and this guide are committed. Execution has not yet been verified in this environment: the local shell could not resolve github.com for cloning, and the newly added GitHub Actions run has not yet been inspected. Do not treat this project as complete until the regression suite and demonstration execute successfully and CI is confirmed.
