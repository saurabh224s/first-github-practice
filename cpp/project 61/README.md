# C++ Project 61 — ByteHeapify

## Summary
ByteHeapify builds and validates binary min-heaps or max-heaps from byte arrays. It is a small reusable C++20 library with no third-party dependencies.

## Architecture and working structure
The public API selects min or max ordering. Bottom-up construction starts at the final parent and sifts each node down. Validation checks every child against its parent. The array representation uses children 2i+1 and 2i+2.

## Beginner-to-advanced explanation
A heap is not a fully sorted array: it only guarantees that each parent has priority over its children. Building from the bottom is O(n), while inserting each item individually would take O(n log n). Validation is O(n). Equal values are valid in either heap.

## Complexity
- Build heap: O(n) time, O(1) auxiliary space.
- Validate heap: O(n) time, O(1) auxiliary space.
- Storage: O(n) for the supplied vector.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 61`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`
4. Build: `cmake --build build --config Release`
5. Test: `ctest --test-dir build --output-on-failure -C Release`
6. Run: `./build/byte_heapify_demo` (Windows: `build\Release\byte_heapify_demo.exe`).

## Expected demonstration
```
min-heap: 1 2 3 7 5 8 9
valid=yes
```

## Scope
This project operates on unsigned bytes and mutates the supplied vector in place. It does not provide a dynamic priority-queue interface.


## Verification record

The committed source was independently reproduced in a clean temporary directory and built with GNU C++ 14.2.0 in Release mode using `-Wall -Wextra -Wpedantic -Werror`. CTest passed 1/1; the test executable reported 10 checks passed; the demonstration printed the expected min-heap and `valid=yes`. This verifies the implementation source and tests. GitHub Actions run #1 (run ID `51471756232`) completed successfully on 2026-12-24. The `build-test` job conclusion was `success`; checkout, Release CMake configuration, strict-warning compilation, regression tests, demonstration, and job completion all reported success. The independently reproduced local GNU C++ 14.2.0 Release build and 10 regression checks also passed. Project 61 is complete; Project 62 has not started.
