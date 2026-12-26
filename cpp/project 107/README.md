# C++ Project 107 — ByteWindowErrorOutliers

## Summary
ByteWindowErrorOutliers identifies unusually large prediction residuals with Tukey's 1.5×IQR rule. A residual is predicted minus actual, so positive means over-prediction and negative means under-prediction. The result includes Q1, Q3, IQR, lower/upper fences, every residual, and the original indices classified as outliers.

For eight actual values of 20 and predictions `20 21 19 20 22 20 20 50`, residuals are `0 1 -1 0 2 0 0 30`. The nearest-rank quartiles are Q1=0 and Q3=1; IQR=1; fences are -1.5 and 2.5. Only index 7 (residual +30) is an outlier.

## Architecture / working structure
```text
paired actual/predicted spans
  -> validate nonempty equal-length input
  -> compute signed residuals and a fixed 511-bin frequency table
  -> find nearest-rank Q1 and Q3
  -> calculate IQR and Tukey fences
  -> compare each original residual with the fences
  -> return residuals and original outlier indices
```
- `include/codec/byte_window_error_outliers.hpp`: result type and public API.
- `src/byte_window_error_outliers.cpp`: residual histogram, quartiles, fences and classification.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_outliers.cpp`: 18 always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, strict warnings and CTest.
- `.github/workflows/byte-window-error-outliers.yml`: hosted build and test workflow.

## Beginner explanation
Imagine a model predicts values and most predictions are close to the truth, but one prediction is far away. Looking only at the average error can hide that unusual case. This project looks at the middle half of the residuals and marks observations far outside that typical spread. Positive residuals indicate predictions that are too high; negative residuals indicate predictions that are too low.

## Intermediate explanation
The project first computes `e[i] = int(predicted[i]) - int(actual[i])`. Promoting each byte to int before subtraction preserves negative residuals. Every possible residual is between -255 and +255, so a 511-element frequency table is sufficient. Quartiles use the nearest-rank definition: rank = ceil(p*N), with p=0.25 for Q1 and p=0.75 for Q3. The interquartile range is IQR=Q3-Q1. Tukey fences are Q1-1.5*IQR and Q3+1.5*IQR. A residual strictly below the lower fence or strictly above the upper fence is reported as an outlier. Fence equality is not an outlier.

## Advanced explanation and limitations
Histogram construction is O(N); Q1 and Q3 each scan at most 511 bins; classification is O(N). The output owns O(N) residuals and up to O(N) indices, while the temporary histogram is fixed O(1) storage. The nearest-rank quartile convention is intentionally explicit and may behave differently from interpolated quantile definitions, especially for small samples. Tukey fences flag distributional extremes; they do not prove data corruption or statistical significance. Empty inputs and unequal spans are rejected with `std::nullopt`. Inputs are byte-valued by design.

## API
```cpp
std::optional<ByteWindowErrorOutliers>
byte_window_error_outliers(std::span<const std::uint8_t> actual,
                           std::span<const std::uint8_t> predicted);
```
The result exposes `q1`, `q3`, `interquartile_range`, `lower_fence`, `upper_fence`, `residuals`, `outlier_indices`, and `outlier_count()`.

## Click-by-click run guide
Prerequisites: CMake 3.20+ and a C++20 compiler. GCC, Clang, CMake and Visual Studio Community are free tools.

### Linux
1. Install GCC (or Clang) and CMake using your distribution's package manager.
2. Clone the repository and check out branch `development/project-series`.
3. Open a terminal in the repository root.
4. Configure: `cmake -S "cpp/project 107" -B build/byte-window-error-outliers -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-error-outliers --parallel`.
6. Test: `ctest --test-dir build/byte-window-error-outliers --output-on-failure`.
7. Run: `./build/byte-window-error-outliers/byte_window_error_outliers_demo`.

### macOS
1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake using a free package manager or the official installer.
3. Open Terminal at the repository root.
4. Run the configure, build and CTest commands from the Linux section.
5. Run `./build/byte-window-error-outliers/byte_window_error_outliers_demo`.

### Windows / Visual Studio
1. Install Visual Studio Community and select **Desktop development with C++**.
2. Open **Developer PowerShell for VS** at the repository root.
3. Configure: `cmake -S "cpp/project 107" -B build/byte-window-error-outliers`.
4. Build: `cmake --build build/byte-window-error-outliers --config Release`.
5. Test: `ctest --test-dir build/byte-window-error-outliers -C Release --output-on-failure`.
6. Run: `build\byte-window-error-outliers\Release\byte_window_error_outliers_demo.exe`.

## Expected demonstration
```text
count=8
q1=0
q3=1
iqr=1
lower_fence=-1.5
upper_fence=2.5
outlier_count=1
outlier_index=7 residual=30
```

## Verification status
Local verification on 2026-12-26: GNU C++ 14.2.0, CMake Release configuration, strict warnings (`-Wall -Wextra -Wpedantic -Werror`), build succeeded; CTest 1/1 passed; regression executable reported 18 checks passed; demonstration output matched the values above. Hosted GitHub Actions verification is pending until the branch push triggers the workflow.
