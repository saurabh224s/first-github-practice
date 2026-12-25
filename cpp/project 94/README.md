# C++ Project 94 — ByteWindowFrequency

## Summary

ByteWindowFrequency builds a 256-entry frequency histogram for any half-open window `[begin, end)` of the original byte sequence. It reuses Project 89's occurrence-position index, so it can answer a range query without rescanning or copying the original input.

Example input:

```text
2A 10 2A FF 10 2A 00 FF 2A
```

For window `[2, 8)`, the selected bytes are `2A FF 10 2A 00 FF`:

- `0x00`: 1
- `0x10`: 1
- `0x2A`: 2
- `0xFF`: 2
- all other byte values: 0

## Architecture and working structure

```text
cpp/project 94/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_window_frequency.hpp
├── src/byte_window_frequency.cpp
├── src/main.cpp
└── tests/test_byte_window_frequency.cpp
```

Data flow:

1. Build or reuse Project 89's `BytePositionIndex`.
2. For each of the 256 possible byte values, retrieve its sorted position vector.
3. Use `std::lower_bound(begin)` to find the first included occurrence.
4. Use `std::lower_bound(end)` to find the first excluded occurrence.
5. The distance between those iterators is that byte's frequency in the window.
6. Return a fixed-size `std::array<std::size_t,  256>`.

## Beginner explanation

A frequency histogram answers “how many times does each value appear?” A byte has 256 possible values, from 0 through 255, so the result always has 256 counters. A window chooses a part of the original input. Its start is included and its end is excluded. In the example above, `0x2A` appears twice in the chosen window, so counter 42 is 2.

## Intermediate explanation

The function accepts an existing `BytePositionIndex` and two offsets. Each per-byte position vector is sorted because Project 89 builds it by scanning the input from left to right. Two binary searches isolate the subrange of positions in `[begin, end)`. The histogram is value-initialized, so missing bytes naturally retain count zero.

When `begin >= end`, the function returns an all-zero histogram. An end beyond the input is safe: lower_bound returns the end iterator and the remaining recorded positions are counted. No original input buffer is needed after index construction.

## Advanced explanation and complexity

Let `k_v` be the number of occurrences of byte value `v`.

- Index construction (Project 89): O(n) time and O(n + 256) storage.
- Histogram query: O(sum over v of log(k_v + 1)); bounded by O(256 log(n + 1)).
- Result initialization and storage: O(256), fixed-size.
- Additional per-query storage: O(1).
- Each byte's count is the distance between two iterators into its sorted position vector.

The fixed 256-value domain gives predictable work independent of the selected window length. For repeated queries, the O(n) index build is amortized across queries.

## Build and run — click-by-click

### Prerequisites

Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 94" -B build/byte-window-frequency -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-window-frequency --parallel`.
4. Test: `ctest --test-dir build/byte-window-frequency --output-on-failure`.
5. Run: `./build/byte-window-frequency/byte_window_frequency_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the Linux configure, build, and CTest commands above.
4. Run `./build/byte-window-frequency/byte_window_frequency_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 94" -B build/byte-window-frequency -A x64`.
4. Build: `cmake --build build/byte-window-frequency --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-frequency -C Release --output-on-failure`.
6. Run: `.\build\byte-window-frequency\Release\byte_window_frequency_demo.exe`.

## Regression coverage

The always-active regression executable checks full and interior ranges, inclusive/exclusive boundaries, repeated values, absent values, one-position ranges, empty and reversed windows, ranges beyond the input, empty input, byte boundaries 0x00/0x7F/0x80/0xFF, and the histogram-total invariant.

## Verification status

Implementation, CMake, regression tests, demonstration, and dedicated GitHub Actions workflow are committed. Hosted CI has been triggered by the workflow addition; its result must be checked before marking Project 94 complete. No local test execution is claimed in this checkpoint.

## Status

Project 94 is active. Do not start Project 95 until the workflow is green, any failures are corrected, and the final verification record and root tracker are committed.
