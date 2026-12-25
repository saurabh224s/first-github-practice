# C++ Project 99 — ByteWindowSkewness

## Summary
Measure asymmetry in a selected byte window using the third central moment and standardized population skewness. Positive skew indicates a longer high-value tail; negative skew indicates a longer low-value tail. C++20 and standard-library only.

## Example
For `0 0 0 1`: count=4, mean=0.25, population variance=0.1875, third central moment=0.09375, and standardized skewness approximately 1.154701. A symmetric distribution such as `1 2 3 4` has skewness 0. A constant window has zero variance, so standardized skewness is mathematically undefined; the API represents it with an empty optional.

## Architecture and working structure
Input bytes -> Project 89 BytePositionIndex -> Project 94 256-bin frequency histogram -> weighted mean -> second and third central moments -> standardized skewness.
- `include/codec/byte_window_skewness.hpp`: result type and API.
- `src/byte_window_skewness.cpp`: frequency-based moment calculation.
- `src/main.cpp`: runnable demonstration.
- `tests/test_byte_window_skewness.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 build and CTest.
- `.github/workflows/byte-window-skewness.yml`: hosted build/test.

## Beginner explanation
Skewness describes whether a distribution leans toward larger or smaller values. If most bytes are small but a few are very large, the high-value tail is longer and skewness is positive. If most are large but a few are unusually small, skewness is negative. A balanced distribution has skewness near zero.

## Intermediate explanation
For values x, mean mu, and population size N, the second central moment is m2=sum((x-mu)^2)/N and the third central moment is m3=sum((x-mu)^3)/N. Standardized skewness is m3/(m2^(3/2)). The implementation computes these sums using a 256-value frequency table, multiplying each contribution by its count. Windows are half-open [begin,end). Empty, reversed, and no-data windows return nullopt.

## Advanced explanation
Accumulation uses long double and a two-pass central-moment calculation, avoiding cancellation-prone raw-moment subtraction. These are population moments (denominator N), not a finite-sample bias-corrected estimator. When variance is zero, standardized skewness is undefined and standardized_skewness is empty. Histogram lookup is O(256 log(n+1)); moment accumulation is O(256); extra query storage is O(256); index construction is O(n).

## API
`std::optional<ByteWindowSkewness> byte_skewness_in_window(const BytePositionIndex&, std::size_t begin, std::size_t end)`.
The result contains count, mean, population_variance, population_third_central_moment, and optional standardized_skewness.

## Click-by-click run guide
Prerequisites: C++20 compiler and CMake 3.20+. Free choices include GCC, Clang, and CMake.

### Linux
1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 99" -B build/byte-window-skewness -DCMAKE_BUILD_TYPE=Release`
3. Build: `cmake --build build/byte-window-skewness --parallel`
4. Test: `ctest --test-dir build/byte-window-skewness --output-on-failure`
5. Run: `./build/byte-window-skewness/byte_window_skewness_demo`

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands above.
4. Run `./build/byte-window-skewness/byte_window_skewness_demo`.

### Windows / Visual Studio
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 99" -B build/byte-window-skewness -A x64`
4. Build: `cmake --build build/byte-window-skewness --config Release --parallel`
5. Test: `ctest --test-dir build/byte-window-skewness -C Release --output-on-failure`
6. Run: `build\byte-window-skewness\Release\byte_window_skewness_demo.exe`

## Regression coverage
The suite checks symmetric, positive-skew, negative-skew, constant/zero-variance, partial, clamped, empty, reversed, out-of-range, empty-input, and unsigned-byte-extreme windows. The executable prints its actual check count.

## Verification status
Hosted verification: GitHub Actions ByteWindowSkewness run #2 (ID 51850229045, commit 81851c9d3db7f3c3df33f5340f095dcd6e6c0e8a) succeeded on 2026-12-26. Release configure, strict-warning build, CTest 1/1, and the demonstration passed; the source contains 25 always-active check calls. No local test result is claimed because a fresh clone failed with GitHub DNS resolution.

## Status
Project 99 is complete: source, tests, documentation, demo, and hosted CI verification are committed. Project 100 has not started.
