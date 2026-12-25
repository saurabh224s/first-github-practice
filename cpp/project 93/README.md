# C++ Project 93 — ByteDistinctWindow

## Summary

ByteDistinctWindow returns the distinct byte values that occur inside a half-open input-position window `[begin, end)`. It reuses Project 89's 256-bucket occurrence-position index. Each bucket is already sorted by original input offset, so one lower-bound search determines whether that byte occurs in the requested window. Results are returned in ascending unsigned-byte order.

Example input:

```text
2A 10 2A FF 10 2A 00 FF 2A
```

For `[2, 8)`, the bytes in the window are `2A FF 10 2A 00 FF`; the distinct result is `00 10 2A FF`.

## Architecture and working structure

```text
cpp/project 93/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_distinct_window.hpp
├── src/byte_distinct_window.cpp
├── src/main.cpp
└── tests/test_byte_distinct_window.cpp
```

The Project 89 index stores one sorted vector per possible byte value. The query examines all 256 buckets. For each bucket, `std::lower_bound(begin)` finds its first occurrence at or after the inclusive start. If that occurrence exists and is less than the exclusive end, the byte is included once in the result.

## Beginner explanation

A window selects part of the original byte sequence. Distinct means repeated values are listed only once. For example, the window `2A FF 10 2A 00 FF` contains four different values: `00`, `10`, `2A`, and `FF`. The output is sorted by numeric byte value, not by the order in which each value first appeared.

## Intermediate explanation

The function accepts the existing `BytePositionIndex` plus `begin` and `end`. It does not need the original byte buffer. For each byte value from 0 through 255, it binary-searches that byte's position vector. If the first position at or after `begin` is still less than `end`, at least one occurrence lies in the window.

Empty or reversed windows (`begin >= end`) return an empty vector. End positions beyond the indexed input are safe: they simply include all remaining positions.

## Advanced explanation and complexity

Let `k_v` be the occurrence count for byte value `v`, and let `d` be the number of distinct byte values in the window.

- Building the Project 89 index: O(n) time and O(n + 256) storage.
- Query: O(sum(log(k_v + 1))) across 256 buckets, bounded by O(256 log(n + 1)).
- Output construction: O(d), with at most 256 values.
- Auxiliary result storage: O(d), bounded by 256 byte values.
- No scan of the original input and no occurrence-vector copies are required.

The fixed 256-value domain makes the query predictable and independent of window length. For workloads with many queries, the reusable position index amortizes its O(n) construction cost.

## Build and run — click-by-click

### Prerequisites

Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 93" -B build/byte-distinct-window -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-distinct-window --parallel`.
4. Test: `ctest --test-dir build/byte-distinct-window --output-on-failure`.
5. Run: `./build/byte-distinct-window/byte_distinct_window_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the configure, build, and CTest commands shown in the Linux section.
4. Run `./build/byte-distinct-window/byte_distinct_window_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 93" -B build/byte-distinct-window -A x64`.
4. Build: `cmake --build build/byte-distinct-window --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-distinct-window -C Release --output-on-failure`.
6. Run: ` .\build\byte-distinct-window\Release\byte_distinct_window_demo.exe`.

## Expected demonstration

```text
window=[2,8) distinct=4 bytes=0x00,0x10,0x2A,0xFF
window=[0,9) distinct=4 bytes=0x00,0x10,0x2A,0xFF
window=[4,4) distinct=0 bytes=none
```

## Regression coverage

The regression executable contains 17 always-active checks covering full/interior/single-position windows, inclusive and exclusive boundaries, empty/reversed/out-of-range windows, empty input, duplicate suppression, unsigned byte ordering, and values at 0x00, 0x7F, 0x80, and 0xFF.

Verification: GitHub Actions ByteDistinctWindow run #1 (ID 51806179206) succeeded on 2026-12-25. Checkout, Release CMake configuration, strict-warning compilation, CTest regression suite, demonstration, and job completion all passed. The regression executable reports 17 always-active checks. No local test pass is claimed; hosted CI is the verified execution environment.

## Status

Project 93 is complete. Project 94 is next and has not started.
