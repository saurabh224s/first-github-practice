# C++ Project 50 — BitGap

BitGap finds the longest run of zero bits bounded by set bits in an unsigned 64-bit integer. It is a dependency-free C++20 library and command-line tool.

## Examples
- `bitgap 9` prints `2` because binary 1001 contains two bounded zero bits.
- `bitgap 529` prints `4`.
- `bitgap 20` prints `1`; trailing zeroes do not count.
- Zero and values with fewer than two set bits have gap zero.

## Architecture
`src/main.cpp` validates one decimal argument with `std::from_chars`; `include/bitgap/bit_gap.hpp` exposes the library API; `src/bit_gap.cpp` scans all 64 positions; `tests/test_bit_gap.cpp` contains ten always-active checks. CMake builds the library, CLI, and CTest target.

## Beginner to advanced
A binary gap is a sequence of zeroes with a one on both sides. The algorithm scans from least-significant to most-significant bit. Before the first one, zeroes are ignored. After a one, zeroes are counted; the next one closes that gap and updates the maximum. Zeroes after the final one are ignored. The fixed 64-step scan is O(64), therefore O(1) time and O(1) space. The implementation never shifts by 64.

## Build and run — click by click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in `cpp/project 50`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/bitgap 529` (expected output: `4`).
7. On Windows, run `build\Release\bitgap.exe 529`.

Invalid, signed, negative, or out-of-range input is rejected with exit status 2. The tool measures bits in a single uint64_t; it does not process arbitrary-length binary strings.

## Verification record

GitHub Actions BitGap run #1 (run ID `51227509831`) completed successfully on 2026-12-23. The `build-test` job conclusion was `success`: Release CMake configuration, strict-warning compilation, CTest regression tests, CLI examples for 9, 529, and 20, and negative-input rejection all passed. This is hosted CI evidence. No separate local execution is claimed.
