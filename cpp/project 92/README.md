# C++ Project 92 — BytePositionWindow

## Summary

BytePositionWindow queries all occurrences of one byte whose original input offsets fall inside a half-open interval `[begin, end)`. It reuses Project 89's sorted 256-bucket occurrence index and uses two binary searches to return a compact half-open range of indices into the selected bucket. No occurrence list is copied.

Example input:

```text
2A 10 2A FF 10 2A 00 FF 2A
```

For byte `0x2A` and input window `[2, 8)`, the matching original offsets are `2,5`. The API returns bucket-index range `[1,3)`; those two values can be read from `index.positions[0x2A]`.

## Architecture and working structure

```text
cpp/project 92/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_position_window.hpp
├── src/byte_position_window.cpp
├── src/main.cpp
└── tests/test_byte_position_window.cpp
```

Project 89 builds the index in one pass. Each byte bucket is sorted because positions are appended while scanning input from left to right. Project 92 applies `lower_bound(begin)` to find the first included occurrence, then `lower_bound(end)` to find the first excluded occurrence. The returned pair indexes the bucket; it does not contain original input offsets itself.

## Beginner explanation

Imagine the positions for byte `0x2A` are `[0, 2, 5, 8]`. Asking for window `[2, 8)` includes position 2 and 5 but excludes 8. The answer is therefore the middle two entries. The begin boundary is included; the end boundary is excluded.

## Intermediate explanation

The result is a `BytePositionWindow` with `first_index` and `one_past_last_index`. Iterate from the first index while smaller than the one-past-last index. `size()` gives the number of matches and `empty()` tests whether there are any. This is a view-like index range over the existing vector: it avoids allocations and copies, while the caller retains ownership of the `BytePositionIndex`.

Invalid or empty intervals (`begin >= end`) return an empty range. An interval beyond the input naturally returns empty through the lower-bound searches.

## Advanced explanation and complexity

Let `k` be the number of occurrences of the requested byte.

- Index construction (Project 89): O(n) time and O(n + 256) storage.
- Window query: O(log k) time (two binary searches).
- Additional query storage: O(1).
- Enumerating the returned matches: O(m), where m is the number of matches.
- No allocations or copies occur during a query.

The two indices satisfy `0 <= first_index <= one_past_last_index <= k`. The corresponding original positions are exactly those `p` for which `begin <= p < end`.

## Build and run — click-by-click

### Prerequisites

Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 92" -B build/byte-position-window -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-position-window --parallel`.
4. Test: `ctest --test-dir build/byte-position-window --output-on-failure`.
5. Run: `./build/byte-position-window/byte_position_window_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown above.
4. Run `./build/byte-position-window/byte_position_window_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 92" -B build/byte-position-window -A x64`.
4. Build: `cmake --build build/byte-position-window --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-position-window -C Release --output-on-failure`.
6. Run: `.\build\byte-position-window\Release\byte_position_window_demo.exe`.

## Expected demonstration

```text
byte=0x2A count=2 positions=2,5
byte=0xFF count=2 positions=3,7
byte=0x55 count=0 positions=none
```

## Regression coverage

The test executable has 17 always-active checks for full ranges, interior boundaries, exact begin/end semantics, single matches, absent bytes, empty/reversed windows, ranges beyond the input, and empty input.

Verification record: GitHub Actions BytePositionWindow run #3 (ID 51799056192, head commit 101db64abe372f6f6f4108fe16aa70d494cff72f) succeeded on 2026-12-25. Checkout, Release CMake configuration, strict-warning compilation, CTest regression suite, demonstration, and job completion all passed. The workflow reported all 17 always-active regression checks passing. A local clone/build was not possible in this run because GitHub DNS resolution failed; no local test pass is claimed.

## Status

Project 92 is complete. Project 93 is next and has not started.
