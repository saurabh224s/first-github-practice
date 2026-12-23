# C++ Project 58 — ByteDeque

ByteDeque is a fixed-capacity double-ended byte queue (deque). It supports insertion and removal at both ends in O(1) time. It uses C++20 and the standard library only.

## Features
- push_front / push_back insert at either end.
- pop_front / pop_back remove from either end.
- Fixed capacity; no allocation after construction.
- Failed operations return false and preserve output arguments.
- Circular wrap-around at both ends.
- clear, size, capacity, empty, and full.

## Architecture
A vector owns the fixed byte storage. head_ is the first occupied slot, tail_ is the next free slot after the last occupied byte, and size_ distinguishes full from empty. The invariant is 0 <= size <= capacity. Both ends wrap using modulo capacity. Capacity zero is rejected, so modulo is always valid.

## Beginner example
Create capacity four. Push back 20 and 30, then push front 10. Popping front returns 10, then 20, then 30. Popping back returns the newest byte first. When full, a push returns false; when empty, either pop returns false without changing the output variable.

## Advanced notes
All four mutations are O(1); storage is O(capacity). The container stores bytes rather than arbitrary objects and is single-threaded, not thread-safe. Fixed allocation happens at construction. The indices remain in [0, capacity) after every operation. size_ distinguishes full from empty when head_ equals tail_.

## Working structure
- include/deque/byte_deque.hpp: public API and state.
- src/byte_deque.cpp: circular index operations.
- src/main.cpp: demonstration of both removal directions.
- tests/test_byte_deque.cpp: always-active regression checks.
- CMakeLists.txt: C++20 library, demo, and CTest target.

## Click-by-click run guide

### Linux
1. Install GCC 12+ or Clang 15+ and CMake 3.20+.
2. Clone the repository and check out development/project-series.
3. Open a terminal in cpp/project 58.
4. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
5. Build: cmake --build build --parallel
6. Test: ctest --test-dir build --output-on-failure
7. Run: ./build/bytedeque_demo

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Follow the same configure, build, test, and run commands as Linux.

### Windows
1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in cpp\project 58.
3. Configure: cmake -S . -B build
4. Build: cmake --build build --config Release
5. Test: ctest --test-dir build -C Release --output-on-failure
6. Run: build\Release\bytedeque_demo.exe

## Verification record
Built the committed implementation locally with GNU C++ 14.2.0 in Release mode using -Wall -Wextra -Wpedantic -Werror. CTest passed 1/1 and the executable reported 38 checks passed. The demonstration printed front-pop values 10 20 30 40 and back-pop values 8 7 6. GitHub Actions ByteDeque run #1 (run ID 51417149342, commit 0897a8364535cd7099241c29cab0d4e9098cc444) completed successfully on 2026-12-23. The build-test job's checkout, Release configure, strict-warning build, regression tests, demonstration, and job completion steps all succeeded.
