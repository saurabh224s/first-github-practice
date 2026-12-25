# C++ Project 90 — BytePositionRank

## Summary

BytePositionRank answers how many times a byte occurs before a position, or inside a half-open position range. It reuses Project 89's sorted occurrence-position index and uses binary search rather than scanning the original byte sequence.

Example input:

```text
2A 10 2A FF 10 2A 00 FF 2A
```

- `rank_before(0x2A, 5)` returns 2: matching offsets 0 and 2 are strictly before 5.
- `rank_before(0x2A, 9)` returns 4.
- `rank_in_range(0xFF, 2, 8)` returns 2 because the half-open range [2, 8) contains offsets 3 and 7.
- An absent byte has rank zero.

## Architecture and working structure

```text
cpp/project 90/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_position_rank.hpp
├── src/byte_position_rank.cpp
├── src/main.cpp
└── tests/test_byte_position_rank.cpp
```

Project 90 depends on Project 89's `BytePositionIndex`. Each byte's positions are stored in ascending order. `rank_before` applies `std::lower_bound` to the selected byte bucket and returns the iterator distance, which is exactly the count of positions smaller than the boundary. `rank_in_range(a,b)` subtracts the count before `a` from the count before `b`.

## Beginner explanation

Imagine that a byte appears at offsets 0, 2, 5, and 8. The number of occurrences before position 5 is two, because only offsets 0 and 2 are strictly smaller than 5. Position 5 itself is not included. This strict boundary rule makes the prefix interval `[0, position)` unambiguous.

A range is also half-open: `[begin, end)` includes begin and excludes end. That lets adjacent ranges fit together without counting a boundary twice.

## Intermediate explanation

The occurrence list is already sorted because Project 89 builds it by scanning input from left to right. Binary search finds the first stored offset that is not less than the requested boundary. The iterator's distance from the beginning is the rank.

The range query is the difference of two prefix ranks:
`count([begin,end)) = rank_before(end) - rank_before(begin)`.

Reusing the index avoids copying or rescanning the original input. A reversed range is rejected with `std::invalid_argument`; an empty range returns zero.

## Advanced notes and complexity

Let k be the number of occurrences of the selected byte.

- Build/index cost: inherited from Project 89, O(n) time and O(n + 256) storage.
- Prefix rank query: O(log k) time.
- Range count: two O(log k) rank queries, still O(log k).
- Additional query storage: O(1).
- Boundaries beyond the input length are well-defined and count all indexed positions.
- The index owns its position vectors and is independent of the original input buffer.

## Build and run — click-by-click

### Prerequisites

Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free development tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 90" -B build/byte-position-rank -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-position-rank --parallel`.
4. Test: `ctest --test-dir build/byte-position-rank --output-on-failure`.
5. Run: `./build/byte-position-rank/byte_position_rank_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown in the Linux section.
4. Run `./build/byte-position-rank/byte_position_rank_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 90" -B build/byte-position-rank -A x64`.
4. Build: `cmake --build build/byte-position-rank --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-position-rank -C Release --output-on-failure`.
6. Run: `.\build\byte-position-rank\Release\byte_position_rank_demo.exe`.

## Expected demonstration

```text
byte=0x2A rank_before_5=2
byte=0x2A rank_before_9=4
byte=0xFF rank_in_[2,8)=2
byte=0x55 rank_before_9=0
```

## Regression coverage

The regression executable covers empty prefixes, strict boundary inclusion/exclusion, prefix boundaries at and beyond the sequence length, multiple byte values, absent values, zero and maximum byte values, full/middle/singleton/empty ranges, and rejection of reversed ranges.

Local verification: GNU C++ 14.2.0 and CMake Release configuration/build succeeded with strict warnings (-Wall -Wextra -Wpedantic -Werror); CTest passed 1/1 and the regression executable reported 20 checks passed. The demonstration output matched the examples. The local verification used a reconstructed build workspace because a fresh clone could not be made: this runtime could not resolve github.com via DNS. Hosted verification: GitHub Actions BytePositionRank run #2 (ID 51784470763, triggered by commit 16d5c79616d39406fa8cb1688df2889009ceea87) completed successfully on 2026-12-25. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all succeeded. Project 90 is complete; Project 91 is next.
