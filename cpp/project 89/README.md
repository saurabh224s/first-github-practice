# C++ Project 89 — BytePositionSelect

## Summary

BytePositionSelect builds a 256-bucket occurrence index for a byte sequence and answers: "Where is the zero-based *k-th occurrence* of this byte?" It returns the original zero-based position or `std::nullopt` when that occurrence does not exist.

Example input:

```text
2A 10 2A FF 10 2A 00 FF
```

Queries:
- byte `2A`, occurrence 0 → position 0
- byte `2A`, occurrence 2 → position 5
- byte `FF`, occurrence 1 → position 7
- byte `55`, occurrence 0 → absent

Occurrence numbering is zero-based. This is an in-memory index, not a file format or a succinct/compressed index.

## Architecture and working structure

```text
cpp/project 89/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_position_select.hpp
├── src/byte_position_select.cpp
├── src/main.cpp
└── tests/test_byte_position_select.cpp
```

The API stores an `std::array<std::vector<std::size_t>, 256>`. During construction, it scans the input once and appends each input offset to the bucket selected by that byte's numeric value. Since scanning is left-to-right, each bucket is already sorted by original position. A query indexes one bucket and then indexes its vector.

## Beginner explanation

A byte can have any value from 0 through 255, so an array with 256 buckets is enough to represent every possible byte. Each bucket is a list of positions where that byte appears. For example, the byte `0x2A` at offsets 0, 2, and 5 produces bucket `[0, 2, 5]`. Asking for occurrence 1 returns the second item, offset 2.

## Intermediate explanation

`build_position_index` accepts `std::span<const std::uint8_t>`, so callers can pass arrays or vectors without copying the input. The returned index owns its vectors and does not retain references to the caller's input. `select_position` is constant-time: it selects the byte bucket, checks the occurrence against the bucket size, and returns an optional offset.

## Advanced notes and complexity

Let n be the input length and k be the number of occurrences of the queried byte.

- Build time: O(n), with one append per input byte.
- Query time: O(1) worst case for vector indexing and bounds check.
- Auxiliary storage: O(n + 256) entries/bucket headers.
- Index lifetime: independent of the input buffer after construction.
- Position type: `std::size_t`; positions are zero-based.
- Missing results: `std::optional<std::size_t>`, avoiding sentinel collisions.

This is a direct-address index. Its 256 buckets are efficient for byte alphabets; the same design does not scale to very large key domains.

## Build and run — click-by-click

### Prerequisites

Install a C++20 compiler and CMake 3.20 or newer. Both are free and open source (for example GCC/Clang and CMake).

### Linux

1. Open a terminal.
2. Change directory to the repository root.
3. Configure: `cmake -S "cpp/project 89" -B build/byte-position-select -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/byte-position-select --parallel`.
5. Test: `ctest --test-dir build/byte-position-select --output-on-failure`.
6. Run: `./build/byte-position-select/byte_position_select_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown above.
4. Run `./build/byte-position-select/byte_position_select_demo`.

### Windows (Visual Studio)

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 89" -B build/byte-position-select -A x64`.
4. Build: `cmake --build build/byte-position-select --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-position-select -C Release --output-on-failure`.
6. Run: `.\build\byte-position-select\Release\byte_position_select_demo.exe`.

## Expected demonstration

```text
byte=0x2A occurrence=0 position=0
byte=0x2A occurrence=2 position=5
byte=0xFF occurrence=1 position=7
byte=0x55 occurrence=0 position=none
```

## Regression coverage

The test executable covers first/middle/last occurrence, occurrence past the end, multiple byte values, absent values, zero and maximum byte values, empty input, singleton input, repeated values, and out-of-range occurrence requests. The test count and actual execution result will be recorded only after the executable has been run.

## Current verification status

Implementation, CMake build definition, regression test source, demonstration, documentation, and GitHub Actions workflow have been committed. A local verification build was run from a reconstructed copy of the committed source snapshot using GNU C++ 14.2.0, CMake Release, and -Wall -Wextra -Wpedantic -Werror. The first strict build caught a range-loop structured-binding copy warning in the demonstration; the source was corrected to bind by const reference, then the build succeeded, CTest passed 1/1, all 15 checks passed, and the demonstration output matched the examples. A fresh Git clone could not be performed because DNS resolution for github.com failed. Hosted GitHub Actions BytePositionSelect run #4 (ID 51777281252, head commit d33f3b0cf04344557ad7ae4850c12c22446b9952) completed successfully on 2026-12-25. Release configuration, strict-warning compilation, CTest regression tests, demonstration, and job completion all succeeded. Project 89 is complete.
