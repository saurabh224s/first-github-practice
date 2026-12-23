# C++ Project 48 — BitBounds
BitBounds is a dependency-free C++20 utility for classifying and finding adjacent powers of two in the unsigned 64-bit domain.

## Features
- `is`: report whether a nonzero value is a power of two.
- `floor`: return the greatest power of two not exceeding the value.
- `ceil`: return the least power of two not less than the value.
- Zero is rejected for floor/ceil; ceil reports overflow when the next power would be 2^64.

## Architecture
CLI input is parsed with `std::from_chars`, then dispatched to a small reusable library. The library uses bit operations and C++20 `std::countl_zero`; no allocation or third-party dependencies are required.

## Build and run (click-by-click)
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 48`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/bitbounds ceil 9` (Windows: `build\Release\bitbounds.exe ceil 9`).

## Examples
```text
bitbounds is 16       -> yes
bitbounds floor 19    -> 16
bitbounds ceil 19     -> 32
bitbounds ceil 0      -> error (exit 2)
```

## Beginner to advanced
A positive integer is a power of two when exactly one binary bit is set. The identity `x & (x - 1)` clears the lowest set bit, so the result is zero exactly for powers of two. For floor, `countl_zero` locates the highest set bit and constructs that single-bit value. For ceil, an already-power-of-two value is returned unchanged; otherwise the next bit position is selected. The implementation checks the 64-bit limit before shifting, avoiding undefined behavior and representing overflow with `std::nullopt`.

## Working structure
- `include/bitbounds/bit_bounds.hpp`: public API.
- `src/bit_bounds.cpp`: algorithms.
- `src/main.cpp`: strict CLI parsing and output.
- `tests/test_bit_bounds.cpp`: always-active regression checks.
- `CMakeLists.txt`: build and CTest integration.

## Scope and limitations
Inputs are unsigned decimal integers only. The tool does not allocate memory or inspect machine addresses. Exit status is 0 for successful operations and 2 for invalid input, unsupported operations, zero floor/ceil, or ceil overflow.


## Verification record

GitHub Actions BitBounds run #1 (run ID `51196140642`) completed successfully on 2026-12-23. The `build-test` job conclusion was `success`. Checkout, Release CMake configuration, compilation, CTest, CLI smoke tests, post-checkout cleanup, and job completion all reported success. The project contains 13 always-active regression checks covering zero/one, powers of two, non-powers, the highest 64-bit power, `UINT64_MAX` floor behavior, and ceiling overflow. This record is based on the completed hosted workflow; no independent local execution is claimed.
