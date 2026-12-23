# C++ Project 51 — BitReverse

BitReverse reverses the order of all 64 bits in an unsigned 64-bit integer. It provides a dependency-free C++20 library and a strict decimal CLI.

## Examples
- Input `1` produces `9223372036854775808` (bit 0 moves to bit 63).
- Input `9223372036854775808` produces `1`.
- Input `0` produces `0`.
- Input `18446744073709551615` remains unchanged.

## Architecture
`src/main.cpp` validates exactly one decimal argument with `std::from_chars`. The public API is in `include/bitreverse/bit_reverse.hpp`; `src/bit_reverse.cpp` performs exactly 64 shift-and-append iterations. `tests/test_bit_reverse.cpp` contains eight always-active checks. CMake builds a reusable library, CLI, and CTest target.

## Beginner to advanced
A 64-bit integer has positions 0 through 63. Reversal maps input bit position i to output position 63-i. Each iteration reads the current least-significant bit, shifts the result left, appends that bit, then shifts the input right. The loop always runs 64 times, so runtime is O(64)=O(1) and auxiliary space is O(1). Unsigned arithmetic makes shifts well-defined; no shift count reaches the type width.

## Build and run — click by click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 51`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/bitreverse 1`; expected output is `9223372036854775808`.
7. On Windows, run `build\\Release\\bitreverse.exe 1`.

Invalid, signed, negative, extra, or out-of-range arguments are rejected with exit status 2. The tool reverses exactly 64 bits; it does not reverse variable-length text.

## Verification record — 2026-12-23

- Independently fetched the committed CMake configuration, public header, implementation, CLI, and regression test source from `development/project-series` and built that exact source in a clean temporary directory with GNU C++ 14.2.0.
- Release CMake configure and strict-warning compilation completed successfully.
- CTest: 1/1 test executable passed; its eight always-active regression checks passed.
- CLI checks passed for inputs `1`, `9223372036854775808`, and `0`.
- Negative input `-1` and overflow input `18446744073709551616` were rejected with exit status 2.
- GitHub Actions run #1, run ID `51245345892`, completed with conclusion `success` on 2026-12-23. The build-test job's Release configure, strict-warning build, regression test, and CLI steps all reported success.

Project 51 is complete. Project 52 has not started.
