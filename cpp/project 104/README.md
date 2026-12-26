# C++ Project 104 — ByteWindowRegressionDiagnostics

## Summary

ByteWindowRegressionDiagnostics evaluates predictions against observed unsigned-byte values. It reports signed mean error (prediction minus actual), mean absolute error (MAE), mean squared error (MSE), root mean squared error (RMSE), and maximum absolute error. It is a dependency-free C++20 library and demonstration.

For actual values `10 20 30 40 50` and predictions `12 18 33 39 53`, the signed errors are `+2 -2 +3 -1 +3`. The resulting mean error is 1, MAE is 2.2, MSE is 5.4, RMSE is approximately 2.323790, and maximum absolute error is 3.

## Architecture and working structure

```text
Actual and predicted byte spans
  -> validate equal, non-empty inputs
  -> one pass over paired observations
  -> error = predicted - actual
  -> accumulate signed error, absolute error, squared error
  -> track maximum absolute error
  -> divide accumulated totals by observation count
  -> calculate RMSE = sqrt(MSE)
  -> return diagnostic summary
```

- `include/codec/byte_window_regression_diagnostics.hpp`: public result structure and span-based API.
- `src/byte_window_regression_diagnostics.cpp`: single-pass, constant-space implementation using long-double accumulators.
- `src/main.cpp`: deterministic example.
- `tests/test_byte_window_regression_diagnostics.cpp`: 25 always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, strict compiler warnings, and CTest target.
- `.github/workflows/byte-window-regression-diagnostics.yml`: hosted Release build and test workflow.

## Beginner explanation

A regression model makes predictions. To understand whether those predictions are useful, compare each prediction with the real observation. The difference is called an error or residual. This project summarizes those differences without needing a third-party statistics library.

A positive signed error means the prediction is too high; a negative signed error means it is too low. MAE averages the size of the errors without allowing positive and negative errors to cancel. MSE squares errors, making larger misses count more. RMSE takes the square root of MSE so its unit matches the original byte values. Maximum absolute error reports the single largest miss.

## Intermediate explanation

For N paired values, define `eᵢ = predictedᵢ - actualᵢ`.

- Mean error (bias): `sum(eᵢ) / N`.
- Mean absolute error: `sum(|eᵢ|) / N`.
- Mean squared error: `sum(eᵢ²) / N`.
- Root mean squared error: `sqrt(MSE)`.
- Maximum absolute error: `max(|eᵢ|)`.

The signed mean error measures systematic over- or under-prediction. MAE and RMSE measure typical error magnitude in different ways. RMSE penalizes large misses more strongly because errors are squared before averaging.

## Advanced explanation and edge cases

The implementation uses a single pass and `long double` for accumulated sums. Each byte difference is first promoted to `int`, so subtracting 255 from 0 or vice versa cannot wrap as an unsigned 8-bit operation. The largest possible absolute error is 255; the largest squared error is 65,025.

Empty input and unequal span lengths return `std::nullopt`; a non-empty equal-length pair always has a defined set of these diagnostics, including exact predictions. The API takes `std::span<const std::uint8_t>` and does not own or copy the caller's data.

Time complexity is O(N), and auxiliary space is O(1). MAE and RMSE are not interchangeable: RMSE is more sensitive to outliers. Mean error alone can be misleading because positive and negative errors cancel, which is why the result includes both signed and unsigned summaries.

## API

```cpp
std::optional<ByteWindowRegressionDiagnostics>
byte_window_regression_diagnostics(
    std::span<const std::uint8_t> actual,
    std::span<const std::uint8_t> predicted);
```

## Click-by-click run guide

Prerequisites: CMake 3.20+ and a C++20 compiler. Free toolchain choices include GCC, Clang, CMake, and Visual Studio Community.

### Linux

1. Install GCC or Clang and CMake with your distribution's package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal at the repository root.
4. Configure: `cmake -S "cpp/project 104" -B build/byte-window-regression-diagnostics -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-regression-diagnostics --parallel`.
6. Test: `ctest --test-dir build/byte-window-regression-diagnostics --output-on-failure`.
7. Run: `./build/byte-window-regression-diagnostics/byte_window_regression_diagnostics_demo`.

### macOS

1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake using a free package manager or the official installer.
3. Open Terminal at the repository root.
4. Run the configure, build, and CTest commands from the Linux section.
5. Run `./build/byte-window-regression-diagnostics/byte_window_regression_diagnostics_demo`.

### Windows / Visual Studio

1. Install Visual Studio Community with the **Desktop development with C++** workload and CMake support.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 104" -B build/byte-window-regression-diagnostics -A x64`.
4. Build: `cmake --build build/byte-window-regression-diagnostics --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-regression-diagnostics -C Release --output-on-failure`.
6. Run: `build\\byte-window-regression-diagnostics\\Release\\byte_window_regression_diagnostics_demo.exe`.

## Regression coverage

The 25 always-active assertions cover valid summaries, exact predictions, positive and negative bias, MAE, MSE, RMSE, maximum error, unsigned byte extremes (0 and 255), empty inputs, and unequal lengths.

## Verification status

Local verification on 2026-12-26 used GNU C++ 14.2.0 and CMake Release configuration. Strict-warning compilation completed successfully; CTest passed 1/1, executing all 25 assertions; the demo exited successfully and printed:

`count=5 mean_error=1.000000 mae=2.200000 mse=5.400000 rmse=2.323790 max_absolute_error=3`

Hosted verification: GitHub Actions run #1 `51889363253` succeeded on 2026-12-26. Release configuration, strict-warning build, CTest 1/1 (25 assertions), demonstration, and job completion passed. The hosted demo printed `count=5 mean_error=1.000000 mae=2.200000 mse=5.400000 rmse=2.323790 max_absolute_error=3`. Local GNU C++ 14.2.0 Release verification also passed as described above.

## Status

Project 104 is complete. Project 105 has not started.
