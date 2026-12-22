# C++ Project 47 — BitHamming

BitHamming is a dependency-free C++20 utility that computes the Hamming distance between two unsigned 64-bit integers: the number of bit positions where their binary representations differ.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bithamming 10 13
```

The example prints `3`, because binary `1010` and `1101` differ in three positions.

## Summary and scope

- Accepts two unsigned 64-bit decimal integers.
- Computes the population count of their XOR.
- Prints a decimal distance from 0 through 64.
- Rejects negative, malformed, trailing-junk, and out-of-range input.
- Includes a reusable library, CLI, CMake build, and nine always-active regression checks.
- Uses only the C++20 standard library; no third-party dependencies.
- Compares integer bit patterns, not strings or Unicode text.

## Architecture and working structure

- `include/bithamming/hamming.hpp`: small public API.
- `src/hamming.cpp`: XOR plus C++20 `std::popcount`.
- `src/main.cpp`: strict decimal parsing and CLI output.
- `tests/test_hamming.cpp`: regression tests, including zero and all 64 bits.
- `CMakeLists.txt`: library, executable, and CTest integration.

Data flow: parse two decimal values → XOR their 64-bit representations → count set bits → print the count.

## Beginner-to-advanced explanation

**Beginner:** Hamming distance counts how many bit positions are different. For example, `10` is `1010` and `13` is `1101`. Comparing positions gives three differences.

**Intermediate:** XOR produces a 1 wherever the inputs differ. Therefore the distance is `popcount(lhs ^ rhs)`. For the example, `1010 XOR 1101 = 0111`, which contains three set bits.

**Advanced:** C++20 `std::popcount` is defined for unsigned integer types. The API uses `std::uint64_t`, making the maximum possible distance exactly 64. The operation has constant work for a fixed-width machine word; the implementation delegates efficient population count to the standard library/compiler target. CLI parsing uses `std::from_chars` and verifies that the entire token was consumed.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler (GCC 10+ or Clang 12+ recommended).
2. Clone the repository and switch to `development/project-series`.
3. Open a terminal in `cpp/project 47`.
4. Configure with `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Compile with `cmake --build build --parallel`.
6. Run tests with `ctest --test-dir build --output-on-failure`.
7. Run `./build/bithamming 10 13`; expected output: `3`.
8. Run `./build/bithamming 0 18446744073709551615`; expected output: `64`.
9. Run `./build/bithamming 12 12`; expected output: `0`.
10. Try `./build/bithamming -1 4`; it should reject the input and exit with status 2.

### Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 47`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\bithamming.exe 10 13`.

## Verification record

**Verification record:** Built locally on 2026-12-23 with GNU C++ 14.2.0 in Release mode using strict warnings-as-errors; CTest passed 1/1 (nine always-active checks). CLI checks returned 3 for `10 13`, 64 for `0 18446744073709551615`, and exit code 2 for negative input. GitHub Actions BitHamming run #1 (run ID `51185420370`) completed successfully on 2026-12-23. The `build-test` job concluded `success`; Release CMake configuration, strict-warning compilation, CTest, known-distance CLI, maximum-distance CLI, negative-input rejection, and final job cleanup all passed.
