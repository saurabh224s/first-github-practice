# C++ Project 67 — ByteQuartiles

## Summary
ByteQuartiles computes Q1, the median (Q2), and Q3 for unsigned-byte observations. It uses the nearest-rank definition at 25%, 50%, and 75%. Empty input returns `std::nullopt`; the input collection is preserved.

## Architecture and working structure
The public API is in `include/stats/byte_quartiles.hpp`. The implementation copies and sorts the byte values, then selects the three nearest-rank positions. The demo and regression executable both use the same library.

```text
cpp/project 67/
├── CMakeLists.txt
├── README.md
├── include/stats/byte_quartiles.hpp
├── src/byte_quartiles.cpp
├── src/main.cpp
└── tests/test_byte_quartiles.cpp
```

## Beginner-to-advanced explanation
Quartiles divide an ordered data set into four portions. Q1 is the 25th percentile, Q2 is the median/50th percentile, and Q3 is the 75th percentile. This project deliberately uses nearest-rank: for percentile p and n values, the one-based rank is ceil(p*n/100). Integer arithmetic computes the index without floating-point rounding. Sorting a private copy keeps caller data unchanged. For a very small sample, two or more quartiles can legitimately be the same observation.

## Complexity
Sorting costs O(n log n) time; copying the input costs O(n) auxiliary space. The project favors a simple, auditable implementation over partial-selection optimization.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 67`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run: `./build/byte_quartiles_demo` (Windows: `build\\Release\\byte_quartiles_demo.exe`).

Expected demonstration: `q1=3 median=7 q3=11`.

## Scope and limitations
Values are restricted to 0–255. The estimator is nearest-rank, not an interpolated quartile method. Input is an in-memory vector; this is not a streaming statistics implementation.


## Verification record

GitHub Actions ByteQuartiles run #2 (`51525285457`) completed successfully on 2026-12-24. All eight job steps passed, including Release CMake configuration, strict-warning compilation, CTest regression tests, demonstration, and job cleanup. The demo output was `q1=3 median=7 q3=11`. The CTest suite passed in hosted CI. A separate local CMake build of the matching implementation/test snapshot also passed with GNU C++ 14.2.0, strict warnings, CTest 1/1, 12 checks, and the expected demo output; the repository itself could not be cloned in this run because DNS/network access to github.com was unavailable in the local container.

See [GitHub Actions run #2](https://github.com/saurabh224s/first-github-practice/actions/runs/51525285457).