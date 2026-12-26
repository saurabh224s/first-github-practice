# C++ Project 102 — ByteWindowCorrelation

## Summary

ByteWindowCorrelation computes the Pearson product-moment correlation coefficient for two equally sized sequences of unsigned-byte observations. It also reports each mean, each population variance, and the population covariance. It is C++20 and uses only the standard library.

For the demonstration sequences `10 20 30 40 50` and `15 25 35 45 55`, the result is a perfect positive correlation of `1.0`.

## Architecture and working structure

```text
Two equal-length byte spans
  -> validate pair count (at least two)
  -> first pass: calculate both means
  -> second pass: accumulate covariance and both squared deviations
  -> divide by N for population covariance and variances
  -> normalize covariance by the product of standard deviations
  -> clamp floating-point round-off to [-1, 1]
  -> return metrics and optional Pearson coefficient
```

- `include/codec/byte_window_correlation.hpp`: public result structure and span-based API.
- `src/byte_window_correlation.cpp`: two-pass calculation using long-double intermediates.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_correlation.cpp`: 23 always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, strict warnings, and CTest target.
- `.github/workflows/byte-window-correlation.yml`: hosted Release build and regression workflow.

## Beginner explanation

Correlation describes how two sets of paired values move together. A positive coefficient means larger values in one sequence tend to accompany larger values in the other. A negative coefficient means one tends to rise as the other falls. A coefficient near zero indicates little linear relationship.

Each position forms a pair: left[0] is compared with right[0], left[1] with right[1], and so on. Both spans must therefore have equal length.

## Intermediate explanation

For paired values x and y, compute their means x̄ and ȳ. Population covariance is the average product of deviations:

`cov(x,y) = sum((xᵢ-x̄)(yᵢ-ȳ)) / N`

Population variances are calculated from the squared deviations. Pearson correlation is:

`r = cov(x,y) / (sqrt(var(x)) * sqrt(var(y)))`

The coefficient is mathematically bounded by -1 and +1. The implementation clamps only tiny floating-point excursions beyond those bounds.

## Advanced explanation and edge cases

The implementation uses two passes. The first calculates means; the second accumulates centered products and squares. `long double` intermediates reduce rounding error while keeping the public API simple.

The function returns `std::nullopt` if the spans differ in length or contain fewer than two pairs. If either sequence is constant, its variance is zero and Pearson correlation is undefined; in that case the function returns the other descriptive metrics but leaves `pearson_correlation` empty.

The reported covariance and variances use population denominator N, not sample denominator N-1. Correlation itself is unchanged if all three use the same denominator. Correlation measures linear association, not causation, and can be misleading for nonlinear relationships or outliers.

Complexity is O(N) time and O(1) auxiliary space.

## API

```cpp
std::optional<ByteWindowCorrelation> byte_window_correlation(
    std::span<const std::uint8_t> left,
    std::span<const std::uint8_t> right);
```

## Click-by-click run guide

Prerequisites: CMake 3.20+ and a C++20 compiler. Free options include GCC, Clang, CMake, and Visual Studio Community.

### Linux

1. Install GCC or Clang and CMake using your distribution's package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal at the repository root.
4. Configure: `cmake -S "cpp/project 102" -B build/byte-window-correlation -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-correlation --parallel`.
6. Test: `ctest --test-dir build/byte-window-correlation --output-on-failure`.
7. Run: `./build/byte-window-correlation/byte_window_correlation_demo`.

### macOS

1. Install Xcode Command Line Tools using `xcode-select --install`.
2. Install CMake.
3. Open Terminal at the repository root.
4. Run the configure, build, and CTest commands shown in the Linux section.
5. Run `./build/byte-window-correlation/byte_window_correlation_demo`.

### Windows / Visual Studio

1. Install Visual Studio Community with the **Desktop development with C++** workload and CMake support.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 102" -B build/byte-window-correlation -A x64`.
4. Build: `cmake --build build/byte-window-correlation --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-correlation -C Release --output-on-failure`.
6. Run: `build\byte-window-correlation\Release\byte_window_correlation_demo.exe`.

## Regression coverage

The test executable uses always-active checks for perfect positive and negative correlation, expected means/covariance/variances, constant left and right inputs, alternating inverse values, unsigned byte extremes, one-pair and empty inputs, and mismatched lengths.

## Verification status

Verified on 2026-12-26 through GitHub Actions ByteWindowCorrelation CI run #1 (`51877362384`, workflow commit `d4666e3b90928722f9d39af5f722ad3edc142679`). Ubuntu hosted execution used GNU C++ 15.2.0: Release configuration succeeded, strict-warning compilation succeeded, CTest passed 1/1 (the executable contains 23 always-active checks), and the demonstration printed `count=5 left_mean=30.000000 right_mean=35.000000 population_covariance=200.000000 pearson_correlation=1.000000`. No separate local build or test execution is claimed.

## Status

Project 102 is complete. Project 103 has not started.
