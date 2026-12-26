# C++ Project 116 — ByteWindowErrorRunMagnitudeProfile

## Summary

Build a magnitude profile for maximal consecutive runs of signed prediction residuals. A run continues while adjacent residuals have the same sign: negative, zero, or positive. For every run the library reports its original start index, length, sign, sum and mean absolute magnitude, and peak absolute residual. The overall profile reports observation/run counts, total absolute magnitude, and the minimum, maximum, and average of per-run mean magnitudes.

## Example

Input residuals: `1, 2, -2, -4, 3, 6, 9, -1, -3`

The four runs have lengths `2, 2, 3, 2` and mean absolute magnitudes `1.5, 3, 6, 2`. Total absolute magnitude is 31; the mean of the four run means is 3.125.

## Architecture

```text
residual span
  -> classify each value as negative / zero / positive
  -> detect sign changes
  -> finalize each maximal run
  -> accumulate run magnitude and peak
  -> aggregate profile minimum / maximum / mean
  -> return value-owned result
```

## Working structure

- `include/codec/byte_window_error_run_magnitude_profile.hpp`: public value types and span-based API.
- `src/byte_window_error_run_magnitude_profile.cpp`: single-pass run extraction and aggregation.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_magnitude_profile.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, tests and CTest registration.

## Beginner explanation

A residual is the difference between an actual measurement and a prediction. Consecutive residuals with the same sign form a run. For each run, this program asks: how many observations belong to it, how large are their errors without regard to direction, and what was the largest individual absolute error? Zero residuals form their own runs and are not merged with positive or negative values.

## Intermediate explanation

For residuals (e_i), a run is a maximal half-open interval ([a,b)) for which (operatorname{sign}(e_i)) is constant. Its length is (b-a), total magnitude is (sum_{i=a}^{b-1}|e_i|), and mean magnitude is that sum divided by its length. The peak is (max_{a\le i<b}|e_i|). The overall mean-run-magnitude is the arithmetic mean of the per-run means; it is deliberately not the same as total magnitude divided by observation count.

## Advanced notes

The implementation scans the input once and stores one record per run: O(n) time and O(r) output storage for n observations and r runs. Conversion to long double occurs before absolute value, avoiding signed integer overflow for INT_MIN. The peak field is an int and therefore saturates at INT_MAX when the magnitude of INT_MIN is encountered; aggregate magnitude remains wide. Empty input returns all-zero aggregate fields and no runs. The API does not allocate or mutate the input.

## Build and run — click-by-click

### Prerequisites
Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang and MSVC are supported. No third-party libraries or network access are required after obtaining the source.

### Windows (Visual Studio Developer PowerShell)
1. Open the repository folder in File Explorer.
2. Open **Developer PowerShell for VS** from the Start menu.
3. Change directory to `cpp/project 116`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\Release\byte_window_error_run_magnitude_profile_demo.exe`.

### Linux
1. Open a terminal in the repository.
2. Change directory to `cpp/project 116`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/byte_window_error_run_magnitude_profile_demo`.

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal and change directory to `cpp/project 116`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/byte_window_error_run_magnitude_profile_demo`.

## Expected demonstration summary

The demo uses nine residuals, detects four runs, and reports total absolute magnitude 31 and mean per-run mean magnitude 3.125. Exact decimal formatting is three fractional digits.

## Test coverage

The regression executable checks run boundaries, signs, start indices, lengths, sums, means, peaks, aggregate extrema, empty input, zero-only input, alternating signs, and extreme signed integers. It prints its assertion count only after all checks succeed.

## Limitations

This is a descriptive profile, not a forecast or significance test. Mean run magnitudes can be sensitive to extreme residuals. The per-run peak is represented as a non-negative int and saturates at INT_MAX for INT_MIN; total and mean magnitudes use long double.
