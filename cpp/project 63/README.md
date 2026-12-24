# C++ Project 63 — ByteTopK

## Summary
ByteTopK returns the largest K byte values from an input vector, in descending order. It is a dependency-free C++20 library.

## Architecture and working structure
The API copies the input, uses `std::nth_element` to partition around the Kth-largest boundary, truncates the unused suffix, then sorts the selected prefix in descending order. The caller's input remains unchanged.

## Beginner-to-advanced explanation
A full sort orders every item even when only a small prefix is needed. Selection algorithms instead partition values so that the requested top K are on one side of a boundary. `nth_element` provides average-linear partitioning; sorting the selected K values then produces deterministic descending output.

## Complexity
Expected time is O(n + k log k); the selection algorithm's standard complexity is average linear. Auxiliary storage is O(n) because the API preserves the input by copying it. If k is zero or the input is empty, the result is empty. If k exceeds the input size, all values are returned in descending order.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20+.
2. Open a terminal in `cpp/project 63`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run `./build/byte_top_k_demo` (Windows: `build\\Release\\byte_top_k_demo.exe`).

## Expected demonstration
```text
largest: 9 9 7
```

## Scope
Values are unsigned bytes; output is sorted descending. The input vector is not modified.

## Verification record

GitHub Actions ByteTopK run #2 (run ID `51499683861`, commit `b0d6fce17bd66fc25789d7229d26d7688158ae2e`) completed successfully on 2026-12-24. Release CMake configuration, strict-warning compilation, CTest regression suite, demonstration execution, and job cleanup all reported success. The initial run #1 failed only because the workflow's demo command did not quote a directory path containing a space; the workflow command was corrected and the follow-up run passed. This is hosted CI evidence; no separate local execution is claimed.
