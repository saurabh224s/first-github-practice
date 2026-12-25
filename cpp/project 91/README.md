# C++ Project 91 — BytePositionSeek

## Summary

BytePositionSeek finds the nearest occurrence of a selected byte in either direction from a position boundary. It reuses Project 89's immutable-after-construction occurrence-position index and performs binary search within the selected byte's sorted position list.

Example input:

```text
2A 10 2A FF 10 2A 00 FF 2A
```

- `next_position(index, 0x2A, 3)` returns 5: the first 0x2A at or after offset 3.
- `previous_position(index, 0x2A, 8)` returns 5: the last 0x2A strictly before offset 8.
- Searching for absent byte 0x55 returns `std::nullopt`.

## Architecture and working structure

```text
cpp/project 91/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_position_seek.hpp
├── src/byte_position_seek.cpp
├── src/main.cpp
└── tests/test_byte_position_seek.cpp
```

Project 91 reuses `BytePositionIndex` and `build_position_index` from Project 89. Each bucket is sorted because the original input is scanned from left to right. The next query uses `std::lower_bound` to find the first position greater than or equal to its boundary. The previous query uses the same lower-bound iterator and steps one element backward, thereby selecting the greatest position strictly smaller than the boundary.

## Beginner explanation

Think of each byte as having its own sorted list of places where it appears. For byte 0x2A, the positions are [0, 2, 5, 8].

A forward search starting at 3 chooses 5. A backward search with boundary 8 also chooses 5, because the boundary itself is excluded. If no qualifying position exists, the API returns an empty optional instead of inventing a position.

## Intermediate explanation

Both operations are binary searches over a single occurrence bucket, not scans over the original data. `next_position` uses lower_bound directly. `previous_position` also finds lower_bound(boundary); if that iterator is at begin there is no earlier result, otherwise its predecessor is the answer.

The boundary contracts are deliberately different and explicit:
- Next: position >= from_position (inclusive).
- Previous: position < before_position (exclusive).

These definitions make adjacent forward/backward operations predictable and avoid off-by-one ambiguity.

## Advanced notes and complexity

Let k be the number of occurrences of the requested byte.

- Index construction is inherited from Project 89: O(n) time and O(n + 256) storage.
- Next query: O(log k) time.
- Previous query: O(log k) time.
- Additional query storage: O(1).
- Empty buckets and out-of-range boundaries safely return `std::nullopt`.
- The index owns its vectors and does not depend on the lifetime of the original input span.

## Build and run — click-by-click

### Prerequisites

Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 91" -B build/byte-position-seek -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-position-seek --parallel`.
4. Test: `ctest --test-dir build/byte-position-seek --output-on-failure`.
5. Run: `./build/byte-position-seek/byte_position_seek_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown above.
4. Run `./build/byte-position-seek/byte_position_seek_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 91" -B build/byte-position-seek -A x64`.
4. Build: `cmake --build build/byte-position-seek --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-position-seek -C Release --output-on-failure`.
6. Run: ` .\build\byte-position-seek\Release\byte_position_seek_demo.exe` (remove the leading space if copying the command).

## Expected demonstration

```text
byte=0x2A next_from_3=5
byte=0x2A previous_before_8=5
byte=0x55 next_from_0=none
```

## Regression coverage

The regression executable contains 22 always-active checks for exact-boundary inclusion/exclusion, duplicate occurrences, beginning/end/out-of-range boundaries, absent values, other byte values, zero and maximum bytes, and empty input.

Local verification: GNU C++ 14.2.0, CMake Release configuration/build with `-Wall -Wextra -Wpedantic -Werror`, CTest 1/1, 22 regression checks, and demonstration output verified in this run. The temporary workspace used a faithful local copy of the Project 89 index API/implementation because this runtime did not provide a mounted repository clone.

Hosted verification: GitHub Actions BytePositionSeek run #3 (ID 51791853005) succeeded after the CMake path-with-spaces correction. Final source verification: run #4 (ID 51792031013, triggered by commit 40c763381d960d4f66519682c7d530831e479946) also succeeded on 2026-12-25. Both successful runs passed checkout, Release configuration, strict-warning compilation, regression tests, demonstration, and job completion. The first workflow attempt failed at CMake configuration because the Project 89 dependency path was not quoted; that issue was fixed and the final source was reverified.

## Status

Project 91 is complete. Project 92 is next.
