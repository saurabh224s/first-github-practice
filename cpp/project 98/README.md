# C++ Project 98 — ByteWindowMoments

## Summary
Compute count, arithmetic mean, population variance, and population standard deviation for unsigned byte values inside a half-open input window. The implementation reuses the 256-counter frequency histogram from Project 94.

## Example
For bytes `10 20 10 20 30 30 30 10`, the full-window result is count 8, mean 20, population variance 75, and population standard deviation approximately 8.6603.

## Architecture
1. Project 89 builds a direct-address index of byte occurrence positions.
2. Project 94 obtains the frequency of each byte in [begin,end).
3. First pass computes count and weighted sum.
4. Second pass computes the sum of squared deviations from the mean.
5. Divide by count and take the square root for standard deviation.

## Working structure
- `include/codec/byte_window_moments.hpp`: result type and public API.
- `src/byte_window_moments.cpp`: two-pass statistics calculation.
- `src/main.cpp`: runnable example.
- `tests/test_byte_window_moments.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 build and CTest integration.

## Beginner explanation
The mean is the average byte value. Variance describes how far values typically spread from that average. Standard deviation is the square root of variance, returning the spread to the original byte-value unit. This project calculates those values only for the chosen part of the input.

## Intermediate explanation
A frequency table lets the program process each possible byte value (0 through 255) and its multiplicity instead of revisiting every original position. The mean is sum(value × frequency) / count. Population variance is sum((value − mean)² × frequency) / count. The window is half-open: begin is included and end is excluded. An end beyond the input is naturally clamped by the index. Empty, reversed, or no-data windows return std::nullopt.

## Advanced explanation
Accumulation uses long double for the weighted sum and squared-deviation sum. A two-pass calculation avoids the cancellation risk of E[x²] − E[x]². The population denominator is N, not N−1; this is descriptive statistics for the selected window, not an unbiased sample-variance estimator. With 256 buckets, the histogram query is O(256 log(n+1)); both arithmetic passes are O(256), and additional storage is O(256). The index construction cost is O(n).

## API
`std::optional<ByteWindowMoments> byte_moments_in_window(const BytePositionIndex&, std::size_t begin, std::size_t end)`.
The result contains count, mean, population_variance, and population_standard_deviation.

## Click-by-click run guide

### Prerequisites
Install a C++20 compiler and CMake 3.20 or newer. Free options include GCC, Clang, CMake, and Visual Studio Community.

### Linux
1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 98" -B build/byte-window-moments -DCMAKE_BUILD_TYPE=Release`
3. Build: `cmake --build build/byte-window-moments --parallel`
4. Test: `ctest --test-dir build/byte-window-moments --output-on-failure`
5. Run: `./build/byte-window-moments/byte_window_moments_demo`

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown above.
4. Run the demo executable at `./build/byte-window-moments/byte_window_moments_demo`.

### Windows / Visual Studio
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 98" -B build/byte-window-moments -A x64`
4. Build: `cmake --build build/byte-window-moments --config Release --parallel`
5. Test: `ctest --test-dir build/byte-window-moments -C Release --output-on-failure`
6. Run: `.\build\byte-window-moments\Release\byte_window_moments_demo.exe`

## Regression coverage
23 always-active checks cover full and partial windows, count, mean, population variance, standard deviation, singleton/constant data, end clamping, empty/reversed/out-of-range windows, empty input, and unsigned 0/255 extremes.

## Verification status
Hosted verification: ByteWindowMoments GitHub Actions run #3 (ID 51843336669, commit 38378d1612c321e225c78f7bf06b699183fa7f88) completed successfully on 2026-12-26. Release configuration, strict-warning compilation, CTest 1/1, regression executable, and demonstration all passed. The suite contains 23 always-active checks. A separate local build/test is not claimed because GitHub DNS resolution prevented a fresh clone in this environment.

## Status
Project 98 is complete. Source, tests, documentation, demonstration, and hosted verification are complete. Project 99 is next.
