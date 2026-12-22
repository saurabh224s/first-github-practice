# C++ Project 41 — BitRotateKit

BitRotateKit is a dependency-free C++20 library and CLI for common transformations of unsigned 64-bit words: circular left/right rotation, bit-order reversal, and byte-order reversal.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitrotatekit left 1
./build/bitrotatekit byteswap 72623859790382856
```

The first command prints `2`; the byte-swap example prints `578437695752307201`.

## Summary and scope

- Rotate a 64-bit word left or right by one bit (the library accepts any unsigned count).
- Reverse all 64 bit positions.
- Reverse the order of the eight bytes.
- Strict decimal parsing for the CLI; malformed, negative, and overflowing values are rejected.
- No third-party runtime dependencies; CMake 3.20+ and a C++20 compiler.

This tool transforms integer values; it does not read or write machine memory and does not infer the host CPU's endianness.

## Architecture and working structure

- `include/bitrotate/bit_rotate.hpp`: constexpr rotation API and declarations.
- `src/bit_rotate.cpp`: bit reversal and byte reversal implementations.
- `src/main.cpp`: strict argument parsing and operation dispatch.
- `tests/test_bit_rotate.cpp`: always-active regression checks.
- `CMakeLists.txt`: library, CLI, and CTest targets.

Rotations use shifts and OR after reducing the count modulo 64. A zero effective shift returns the original value, avoiding a shift by 64 (undefined behavior). Bit reversal consumes the low bit and appends it to the result for exactly 64 iterations. Byte swap repeats the same idea in eight-bit groups. All operations are O(64), therefore constant time for this fixed-width type, with O(1) auxiliary space.

## Beginner-to-advanced explanation

**Beginner:** A rotation moves bits around a circular 64-position ring. Bits that leave one end re-enter at the other. Reversal instead mirrors the complete bit sequence. Byte swap reverses eight groups of eight bits.

**Intermediate:** Left rotation by `r` is `(x << r) | (x >> (64-r))`, provided `r` is between 1 and 63. Reducing the requested count modulo 64 and handling zero separately makes the operation safe for every unsigned count.

**Advanced:** Unsigned arithmetic gives defined modulo-2^64 behavior. The API uses `std::uint64_t`, `noexcept`, and constexpr rotations. The CLI uses `std::from_chars` and verifies full token consumption, preventing partial parses and signed-input acceptance.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler (GCC 10+ or Clang 12+ recommended).
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 41`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Compile: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/bitrotatekit left 1`; expect `2`.
8. Try `./build/bitrotatekit reverse 1`; expect `9223372036854775808`.

### Windows

1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 41`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\bitrotatekit.exe left 1`; expect `2`.

## Verification record

Source and regression tests have been committed. GitHub Actions BitRotateKit run #1 (run ID `51081179280`) was triggered by the workflow commit on 2026-12-22. At the latest inspection, its `build-test` job was in progress at Release CMake configuration; compilation, CTest, and CLI checks were pending. No local build or CTest run is claimed in this repository update. Mark the project complete only after the hosted run finishes successfully and its steps are checked.
