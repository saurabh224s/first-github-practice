# C++ Project 40 — BitRun

BitRun is a dependency-free C++20 utility that analyzes the 64-bit representation of an unsigned integer. It reports the longest consecutive run of one bits and zero bits, plus the number of distinct one-runs and zero-runs.

## Quick start
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitrun 60
# longest_ones=4 longest_zeros=58 one_runs=1 zero_runs=1
```
Windows: configure with `cmake -S . -B build`, build with `cmake --build build --config Release`, test with `ctest --test-dir build -C Release --output-on-failure`, and run `build\\Release\\bitrun.exe 60`.

## Summary and features
- Analyze all 64 bits of a `std::uint64_t`, including leading zero bits.
- Report longest consecutive one/zero run lengths.
- Count distinct one-runs and zero-runs.
- Strict unsigned decimal CLI parsing; invalid input exits with code 2.
- C++20, CMake 3.20+, CTest, no third-party runtime dependencies.

## Architecture and working structure
- `include/bitrun/bit_runs.hpp`: public result structure and API.
- `src/bit_runs.cpp`: one-pass bit scanner.
- `src/main.cpp`: strict input parsing and output.
- `tests/test_bit_runs.cpp`: always-active regression checks.
- `CMakeLists.txt`: library, CLI and CTest targets.

The scanner visits positions 0 through 63 (least-significant to most-significant). A transition starts a new run; otherwise the current run length increases. Time complexity is O(64), which is O(1) for the fixed-width input, and auxiliary space is O(1).

## Beginner-to-advanced explanation
**Beginner:** A run is a consecutive group of equal bits. For example, the low eight bits of 60 are `00111100`: four ones together, with zero runs on both sides.

**Intermediate:** The algorithm extracts bit `i` with `(value >> i) & 1`. It tracks the previous bit, current run length, and maximum length. A bit transition increments the corresponding run counter.

**Advanced:** The input is explicitly a 64-bit unsigned value, so leading zeroes are part of the analysis. The loop uses positions 0–63 and never shifts by 64. The API is `noexcept` and uses constant storage. CLI parsing uses `std::from_chars` and rejects trailing characters and overflow.

## Click-by-click run guide
### Linux / macOS
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 40`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/bitrun 60`; expect a longest one-run of 4 and a longest zero-run of 58.
8. Try `./build/bitrun 18446744073709551615`; expect 64 consecutive ones.

### Windows
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\\project 40`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\\Release\\bitrun.exe 60` and check the reported values.

## Verification record
GitHub Actions BitRun run #8 (run ID `51055444358`, commit `269d1b5719c34c074910e2dc30f0a73f023ab3c8`) completed successfully on 2026-12-22. The actual `build-test` job concluded `success`; Release CMake configuration, strict-warning compilation, CTest regression suite, known-example CLI output, and invalid-input exit-code check all reported success.

The preceding run #6 (run ID `51055395905`, commit `faa129f83ccbac3d5c135cf029e134ad2359e765`) failed in CTest because expected values for 64-bit leading-zero runs were incorrect. The test expectations were corrected in commit `269d1b5719c34c074910e2dc30f0a73f023ab3c8`; run #8 verifies that correction. This record is based on hosted GitHub Actions evidence; no separate local build is claimed here.
