# C++ Project 70 — ByteRuns

## Summary
ByteRuns analyzes consecutive runs in a byte sequence. It reports the number of maximal equal-byte runs and the length of the longest run. It is useful for understanding run-length encoding and detecting repeated regions without modifying the input.

## Architecture and working structure
- `include/stats/byte_runs.hpp`: public `Summary` type and analysis API.
- `src/byte_runs.cpp`: single-pass run-boundary detector.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_runs.cpp`: always-active regression checks.
- `CMakeLists.txt`: dependency-free C++20 build and CTest integration.

## Beginner-to-advanced explanation
A run is a maximal contiguous sequence of identical bytes. For example, `1 1 2 2 2 3` has three runs with lengths 2, 3, and 1. The algorithm starts a new run whenever the current byte differs from its predecessor. It tracks the current run length and updates the longest length as it scans.

This is not a frequency histogram: equal values separated by another value belong to different runs. For example, `4 4 9 4` contains three runs, not two.

## Complexity
- Time: O(n), one pass over n bytes.
- Auxiliary space: O(1).
- Input: unchanged.
- Empty input: zero runs and longest run zero.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 70`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run: `./build/byte_runs_demo` (Windows: `build\\Release\\byte_runs_demo.exe`).

Expected demo: `runs=4 longest_run=4`.

## Tests
The regression executable covers empty and single-element input, one long run, alternating values, mixed runs, and byte boundaries 0 and 255. Checks remain active in Release builds.

## Verification record
- Independently fetched the committed source snapshot from `development/project-series` and rebuilt it locally with GNU C++ 14.2.0 in Release mode.
- CMake configure and strict-warning compilation (`-Wall -Wextra -Wpedantic -Werror`) succeeded.
- CTest: 1/1 test target passed; the regression executable reported **12 checks passed**.
- Demonstration output verified: `runs=4 longest_run=4`.
- GitHub Actions run #1 `51545255339` completed successfully on 2026-12-24. The `build-test` job's Release configure, strict-warning build, regression tests, demonstration, and cleanup steps all succeeded.

## Scope
The library analyzes an in-memory byte vector. It does not read files, encode data, or estimate compression ratios.
