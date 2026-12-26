# C++ Project 106 — ByteWindowErrorQuantiles

## Summary
ByteWindowErrorQuantiles builds the signed residual frequency table for paired byte observations and answers nearest-rank quantile queries without sorting or allocating per query. Residual is predicted - actual, in [-255,255]. The fixed 511-bin histogram supports median, p90, p95, p99, and any probability in (0,1].

For actual `10 20 30 40 50` and predicted `12 18 33 39 53`, residuals are `+2 -2 +3 -1 +3`; nearest-rank q50 is +2, q90/q95/q100 are +3.

## Architecture / working structure
```text
paired actual/predicted spans
  -> validate nonempty and equal lengths
  -> count each signed residual in one of 511 bins
  -> quantile(p): rank = ceil(p * N)
  -> scan bins from -255 to +255, accumulating frequencies
  -> return residual at the first cumulative count >= rank
```
- `include/codec/byte_window_error_quantiles.hpp`: fixed histogram result, quantile/median API.
- `src/byte_window_error_quantiles.cpp`: validated builder and nearest-rank selection.
- `src/main.cpp`: reproducible demonstration.
- `tests/test_byte_window_error_quantiles.cpp`: 20 always-active assertions.
- `CMakeLists.txt`: C++20 library, demo, strict warnings, CTest.
- `.github/workflows/byte-window-error-quantiles.yml`: hosted Release build and regression workflow.

## Beginner explanation
A residual is how much a prediction differs from the correct value. Positive values mean over-prediction; negative values mean under-prediction. A quantile answers questions such as “what error is at or below the middle observation?” (median) or “what error is at or below 95% of observations?” This is useful when averages hide tail behavior.

## Intermediate explanation
For each pair, compute eᵢ = int(predictedᵢ) - int(actualᵢ). Byte promotion happens before subtraction, so negative errors remain negative. Map eᵢ to bin eᵢ+255. For probability p, use the nearest-rank definition r=ceil(pN), with valid p in (0,1]. Scan bins in ascending error order and return the first error whose cumulative frequency is at least r. Thus p=1 returns the maximum observed residual.

## Advanced explanation and limitations
The build is O(N); each quantile query scans at most 511 bins, independent of N. The returned object owns 511 size_t counters; query work uses O(1) extra space. The nearest-rank convention is explicit and does not interpolate between observations. p=0, non-finite probabilities, p>1, empty input, and unequal input lengths are rejected with std::nullopt. This is an empirical residual quantile, not a confidence interval or a model-based prediction interval.

## API
```cpp
std::optional<ByteWindowErrorQuantiles>
byte_window_error_quantiles(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted);
std::optional<int> ByteWindowErrorQuantiles::quantile(double probability) const noexcept;
std::optional<int> ByteWindowErrorQuantiles::median() const noexcept;
```

## Click-by-click run guide
Prerequisites: CMake 3.20+ and a C++20 compiler. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux
1. Install GCC or Clang and CMake using your distribution package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal at the repository root.
4. Configure: `cmake -S "cpp/project 106" -B build/byte-window-error-quantiles -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-error-quantiles --parallel`.
6. Test: `ctest --test-dir build/byte-window-error-quantiles --output-on-failure`.
7. Run: `./build/byte-window-error-quantiles/byte_window_error_quantiles_demo`.

### macOS
1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake using a free package manager or the official installer.
3. Open Terminal at the repository root.
4. Run the configure, build, and CTest commands above.
5. Run `./build/byte-window-error-quantiles/byte_window_error_quantiles_demo`.

### Windows / Visual Studio
1. Install Visual Studio Community and select **Desktop development with C++**.
2. Install CMake or use Visual Studio's CMake integration.
3. Open **Developer PowerShell for VS** at the repository root.
4. Configure: `cmake -S "cpp/project 106" -B build/byte-window-error-quantiles`.
5. Build: `cmake --build build/byte-window-error-quantiles --config Release`.
6. Test: `ctest --test-dir build/byte-window-error-quantiles -C Release --output-on-failure`.
7. Run: `build\\byte-window-error-quantiles\\Release\\byte_window_error_quantiles_demo.exe`.

## Expected demonstration
```text
count=5
q0.50=2
q0.90=3
q0.95=3
q1.00=3
```

## Verification status
Local verification on 2026-12-26: GNU C++ 14.2.0, CMake Release configuration, strict warnings (-Wall -Wextra -Wpedantic -Werror), build succeeded; CTest 1/1 passed; the regression executable reported 20 checks passed; demo output matched the values above. Hosted verification: GitHub Actions ByteWindowErrorQuantiles run #1 (ID `51908672099`) completed successfully on 2026-12-26. The job log confirms checkout, Release configuration, strict-warning build, CTest, demonstration, and job completion all passed.
