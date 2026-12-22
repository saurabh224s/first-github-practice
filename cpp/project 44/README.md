# C++ Project 44 — BitScanKit

BitScanKit is a dependency-free C++20 bit-scanning library and CLI for unsigned 64-bit integers. It finds the least-significant set bit, finds the least-significant clear bit, and lists all set-bit positions in ascending order.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitscankit first-set 40
./build/bitscankit first-clear 7
./build/bitscankit list 13
```

Expected outputs: `3`, `3`, and `0,2,3`.

## Summary and scope

- `first-set`: index of the least-significant one bit.
- `first-clear`: index of the least-significant zero bit.
- `list`: all set-bit indices, least-significant first.
- Uses C++20 `std::countr_zero` and unsigned 64-bit values.
- Zero and all-ones edge cases are represented explicitly as `none` for missing positions.
- No third-party dependencies; no filesystem scanning or concurrency behavior.

## Architecture and working structure

- `include/bitscankit/bit_scan.hpp`: reusable public API.
- `src/bit_scan.cpp`: bit-scan algorithms.
- `src/main.cpp`: strict decimal parsing and CLI formatting.
- `tests/test_bit_scan.cpp`: 12 always-active regression checks.
- `CMakeLists.txt`: library, executable, and CTest target.

For enumeration, the implementation locates the lowest set bit with `std::countr_zero`, records the index, and clears that bit using `value &= value - 1`. The loop therefore runs once per set bit rather than once per all 64 positions.

## Beginner-to-advanced explanation

**Beginner:** Binary numbers are made of bits numbered from zero at the right. Decimal 40 is binary 101000, so its first set bit is at position 3.

**Intermediate:** `std::countr_zero(value)` returns the number of zero bits at the right edge. It returns 64 for a zero 64-bit value, so the API checks zero first and represents “no set bit” with `std::nullopt`. The first clear bit is found by applying the same operation to the bitwise complement.

**Advanced:** Repeatedly clearing the least-significant set bit with `x &= x - 1` gives O(k) enumeration time, where k is the population count, and O(k) result storage. The implementation uses unsigned arithmetic and checks sentinel cases before interpreting bit positions.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler.
2. Clone the repository and switch to `development/project-series`.
3. Open a terminal in `cpp/project 44`.
4. Configure with `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build with `cmake --build build --parallel`.
6. Run tests with `ctest --test-dir build --output-on-failure`.
7. Run `./build/bitscankit first-set 40`; expected output is `3`.
8. Run `./build/bitscankit first-clear 7`; expected output is `3`.
9. Run `./build/bitscankit list 13`; expected output is `0,2,3`.
10. Run `./build/bitscankit first-set 0`; expected output is `none`.

### Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 44`.
3. Configure with `cmake -S . -B build`.
4. Build with `cmake --build build --config Release`.
5. Test with `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\bitscankit.exe list 13`; expected output is `0,2,3`.

## Verification record

**Local:** Built the fetched source with GNU C++ 14.2.0 in Release mode and strict warnings-as-errors. CMake configuration and compilation succeeded; CTest passed 1/1 (12 always-active checks). CLI checks returned first-set(40) = 3, first-clear(7) = 3, list(13) = 0,2,3, and first-set(0) = none. Malformed input was rejected with exit status 2.

**Hosted:** GitHub Actions BitScanKit run #1 (run ID `51123033408`) completed successfully on 2026-12-22. The `build-test` job concluded `success`; Release configuration, strict-warning build, CTest, first-set, first-clear, set-bit enumeration, zero-sentinel, and malformed-input checks all passed. Every substantive workflow step reported success.

Project 44 is complete. Project 45 has not started.
