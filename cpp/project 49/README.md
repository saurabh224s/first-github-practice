# C++ Project 49 — BitRank
BitRank is a dependency-free C++20 library and CLI for rank/select queries on a 64-bit bitset.

## Features
- `rank VALUE POSITION`: count set bits from bit 0 through POSITION, inclusive.
- `select VALUE ORDINAL`: return the zero-based position of the ORDINAL-th set bit (ordinal starts at 0).
- Strict unsigned decimal parsing and explicit errors for invalid positions or missing ordinals.

## Architecture and working structure
CLI parsing uses `std::from_chars`; the reusable library uses `std::popcount` for rank and `std::countr_zero` plus clear-lowest-set-bit iteration for select.
- `include/bitrank/bit_rank.hpp`: public optional-returning API.
- `src/bit_rank.cpp`: rank/select algorithms.
- `src/main.cpp`: command-line validation and output.
- `tests/test_bit_rank.cpp`: ten always-active checks.
- `CMakeLists.txt`: C++20 build and CTest integration.

## Beginner to advanced
A bitset is a row of zeroes and ones. Rank answers “how many ones have appeared up to this position?” Select answers “where is the nth one?” Rank masks away bits above the requested position and applies population count. Select repeatedly clears the lowest set bit until the requested ordinal becomes the lowest remaining one; count-trailing-zero then yields its position. The position-63 case is handled without shifting by 64.

## Build and run (click-by-click)
1. Install a C++20 compiler and CMake 3.20+.
2. Open a terminal in `cpp/project 49`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Rank example: `./build/bitrank rank 53 4` (prints `3`).
7. Select example: `./build/bitrank select 88 2` (prints `6`).
8. On Windows, run `build\\Release\\bitrank.exe` with the same arguments.

## Scope
The utility operates on one unsigned 64-bit value, not arbitrary-length bit vectors. Rank positions are inclusive and range from 0 to 63. Select ordinals are zero-based. Invalid input exits with status 2.


## Verification record

Built locally with GNU C++ 14.2.0 in Release mode using strict warnings. CTest passed 1/1 (ten always-active checks); CLI smoke checks returned rank(53,4)=3 and select(88,2)=6. GitHub Actions BitRank run #1 (run ID `51218329971`) completed successfully on 2026-12-23. The `build-test` job reported success for checkout, Release CMake configuration, build, CTest, CLI smoke tests, post-checkout cleanup, and job completion.
