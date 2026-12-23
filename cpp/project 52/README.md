# C++ Project 52 — BitMirror

BitMirror reverses exactly the lowest **W bits** of an unsigned 64-bit integer. Unlike a fixed-width reversal, the caller chooses W; input bits above W are ignored. It provides a dependency-free C++20 library and a strict decimal CLI.

## Examples

- `bitmirror 13 4` prints `11`: binary `1101` becomes `1011`.
- `bitmirror 1 4` prints `8`: `0001` becomes `1000`.
- `bitmirror 9223372036854775808 64` prints `1`.
- Width must be between 1 and 64. Invalid arguments are rejected with exit status 2.

## Architecture and working structure

`src/main.cpp` parses exactly two decimal arguments with `std::from_chars`. The public function is declared in `include/bitmirror/bit_mirror.hpp`; `src/bit_mirror.cpp` validates the width and performs a shift-and-append loop. CMake builds the reusable library, CLI, and CTest regression executable.

## Beginner to advanced

A bit string of width W has positions 0 through W-1. Each loop iteration reads the current least-significant input bit, shifts the result left, appends the bit, and shifts the input right. After W iterations the selected low-order bit sequence has been reversed. Bits above W never enter the loop and are therefore discarded.

The algorithm uses O(W) time and O(1) auxiliary space; because W is capped at 64, it has a fixed upper bound. Unsigned shifts avoid signed-shift pitfalls. The implementation never shifts by 64: each shift count is exactly one.

## Build and run — click by click

1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 52`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/bitmirror 13 4`; expected output: `11`.
7. Windows: run `build\\Release\\bitmirror.exe 13 4`.

## Verification record — 2026-12-23

- Built this project locally with GNU C++ 14.2.0 using CMake Release and `-Wall -Wextra -Wpedantic -Werror`.
- CTest passed 1/1; the executable reported 10 regression checks passed.
- CLI `bitmirror 13 4` printed `11`; `bitmirror 9223372036854775808 64` printed `1`.
- GitHub Actions run #1 (`51264860238`) completed successfully on 2026-12-23. The `build-test` job reported success for Release configuration, strict-warning compilation, regression tests, and CLI checks.

Project 52 is complete. Project 53 is the next project and has not started.
