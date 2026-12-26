# C++ Project 103 — ByteWindowLinearRegression

## Summary

ByteWindowLinearRegression fits an ordinary least-squares straight line to paired unsigned-byte observations. It reports sample count, both means, slope, intercept, population variances, population covariance, and coefficient of determination (R-squared). It is a dependency-free C++20 library and demonstration.

For predictor values `10 20 30 40 50` and response values `15 25 35 45 55`, the fitted model is `response = 5 + 1 * predictor`, with R-squared equal to 1.

## Architecture and working structure

```text
Two equal-length byte spans
  -> validate at least two pairs
  -> first pass: calculate predictor and response means
  -> second pass: accumulate centered xx, yy, and xy sums
  -> slope = xy / xx; intercept = mean_y - slope * mean_x
  -> calculate population variance and covariance summaries
  -> R-squared = xy² / (xx * yy), when response variance is nonzero
  -> return fitted model
```

- `include/codec/byte_window_linear_regression.hpp`: public result structure and span-based API.
- `src/byte_window_linear_regression.cpp`: two-pass least-squares implementation with long-double intermediates.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_linear_regression.cpp`: 25 always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, strict warnings, and CTest target.
- `.github/workflows/byte-window-linear-regression.yml`: hosted Release build and regression workflow.

## Beginner explanation

Linear regression finds a straight line that best summarizes how a response value changes as a predictor value changes. The slope tells how much the predicted response changes when the predictor increases by one. The intercept is the predicted response when the predictor is zero.

Each position is a pair: predictor[0] is matched with response[0], and so forth. Both sequences must have the same length. The program uses the least-squares rule: choose the line that minimizes the sum of squared vertical prediction errors.

## Intermediate explanation

For paired values x and y, calculate means x-bar and y-bar. Define centered sums:

- `Sxx = sum((xᵢ - x̄)²)`
- `Syy = sum((yᵢ - ȳ)²)`
- `Sxy = sum((xᵢ - x̄)(yᵢ - ȳ))`

The least-squares slope is `Sxy / Sxx`; the intercept is `ȳ - slope * x̄`. Population covariance is `Sxy / N`, and population variances are `Sxx / N` and `Syy / N`.

R-squared is `Sxy² / (Sxx * Syy)`. It describes the fraction of response variation explained by this fitted straight-line model for these observations.

## Advanced explanation and edge cases

The implementation uses a centered two-pass calculation to avoid the cancellation risk of raw-moment formulas such as `sum(x*x) - sum(x)²/N`. Accumulation uses `long double`; public results are returned as doubles. R-squared is clamped to [0, 1] to contain tiny floating-point excursions.

Unequal lengths and fewer than two pairs return `std::nullopt`. A constant predictor also returns `std::nullopt`, because Sxx is zero and the least-squares slope is not uniquely determined. A constant response is valid: the slope is zero and the intercept is the constant value, while R-squared is undefined and represented by an empty optional.

The model is descriptive, not causal. Extrapolation outside the observed predictor range can be unreliable, and outliers can strongly affect least-squares fitting. The implementation performs O(N) work and uses O(1) auxiliary space.

## API

```cpp
std::optional<ByteWindowLinearRegression>
byte_window_linear_regression(
    std::span<const std::uint8_t> predictor,
    std::span<const std::uint8_t> response);
```

## Click-by-click run guide

Prerequisites: CMake 3.20+ and a C++20 compiler. Free toolchain choices include GCC, Clang, CMake, and Visual Studio Community.

### Linux

1. Install GCC or Clang and CMake with your distribution's package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal at the repository root.
4. Configure: `cmake -S "cpp/project 103" -B build/byte-window-linear-regression -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-linear-regression --parallel`.
6. Test: `ctest --test-dir build/byte-window-linear-regression --output-on-failure`.
7. Run: `./build/byte-window-linear-regression/byte_window_linear_regression_demo`.

### macOS

1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake using a free package manager or the official installer.
3. Open Terminal at the repository root.
4. Run the configure, build, and CTest commands in the Linux section.
5. Run `./build/byte-window-linear-regression/byte_window_linear_regression_demo`.

### Windows / Visual Studio

1. Install Visual Studio Community with the **Desktop development with C++** workload and CMake support.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 103" -B build/byte-window-linear-regression -A x64`.
4. Build: `cmake --build build/byte-window-linear-regression --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-linear-regression -C Release --output-on-failure`.
6. Run: `build\byte-window-linear-regression\Release\byte_window_linear_regression_demo.exe`.

## Regression coverage

The test executable has 25 always-active assertions covering perfect positive and negative fits, slope and intercept, means, covariance and variances, R-squared, constant response behavior, constant predictor rejection, byte values 0 and 255, empty input, one pair, and unequal lengths.

## Verification status

Verified on 2026-12-26 through GitHub Actions ByteWindowLinearRegression CI run #1 (`51883369135`). Ubuntu hosted execution used GNU C++ 15.2.0: Release configuration succeeded, strict-warning compilation succeeded, CTest passed 1/1 (the executable contains 25 always-active assertions), and the demonstration printed `count=5 predictor_mean=30.000000 response_mean=35.000000 slope=1.000000 intercept=5.000000 population_covariance=200.000000 r_squared=1.000000`. A separate local CMake Release build with GNU C++ 14.2.0, strict warnings, CTest 1/1, all 25 assertions, and the demonstration also succeeded on 2026-12-26.

Expected demonstration for the included exact linear example:

`count=5 predictor_mean=30.000000 response_mean=35.000000 slope=1.000000 intercept=5.000000 population_covariance=200.000000 r_squared=1.000000`

## Status

Project 103 is complete. Project 104 is next and has not started.
