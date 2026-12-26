# C++ Project 108 — ByteWindowErrorMAD

## Summary
Compute robust residual diagnostics using the median absolute deviation (MAD). For each byte pair, residual = predicted - actual. The result reports the residual median, MAD, robust standard-deviation estimate (1.4826 × MAD), three-sigma robust fences, residuals, and original indices outside those fences.

For actual values all equal to 20 and predictions `20 21 19 20 22 20 20 50`, residuals are `0 1 -1 0 2 0 0 30`. The median is 0, MAD is 0.5, robust sigma is 0.7413, fences are approximately ±2.2239, and only index 7 (residual +30) is flagged.

## Architecture / structure
```text
paired byte spans -> validate -> signed residuals
  -> median(residuals) -> absolute deviations
  -> median(absolute deviations) -> robust sigma and fences
  -> classify original residuals -> result
```
- `include/codec/byte_window_error_mad.hpp`: public result and API.
- `src/byte_window_error_mad.cpp`: median, MAD, scale and classification.
- `src/main.cpp`: deterministic example.
- `tests/test_byte_window_error_mad.cpp`: regression assertions.
- `CMakeLists.txt`: C++20 library, demo and CTest.

## Beginner explanation
The median is the middle value after sorting. MAD asks a second question: how far are values from that middle value, typically? Because a few very large errors have limited influence on the median and MAD, these measurements are useful when a dataset contains extreme observations.

## Intermediate explanation
First calculate each signed residual as `int(predicted)-int(actual)`, ensuring subtraction can be negative. Find the median m. Next calculate each absolute deviation `abs(residual-m)`; their median is MAD. Estimate a normal-distribution standard deviation with `robust_sigma = 1.4826 * MAD`. Flag values strictly outside `m ± 3*robust_sigma`. For even-sized samples this project defines median as the arithmetic mean of the two middle sorted values. Fence equality is not flagged.

## Advanced notes and limitations
Sorting makes the implementation O(N log N) time and O(N) auxiliary memory. The result retains O(N) residuals and up to O(N) indices. The 1.4826 consistency factor makes MAD comparable to standard deviation for normally distributed data; it does not make the data normal. If MAD is zero, the fences collapse to the median and any different residual is flagged. This is a deterministic heuristic, not a hypothesis test. Empty or unequal inputs return `std::nullopt`. Byte input bounds residuals to [-255,255].

## API
```cpp
std::optional<ByteWindowErrorMad>
byte_window_error_mad(std::span<const std::uint8_t> actual,
                      std::span<const std::uint8_t> predicted);
```

## Click-by-click run guide
Prerequisites: CMake 3.20+ and a C++20 compiler (GCC, Clang, or Visual Studio Community are free).
1. Clone the repository and check out `development/project-series`.
2. Open a terminal in the repository root.
3. Configure: `cmake -S "cpp/project 108" -B build/byte-window-error-mad -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/byte-window-error-mad --parallel`.
5. Test: `ctest --test-dir build/byte-window-error-mad --output-on-failure`.
6. Run: `./build/byte-window-error-mad/byte_window_error_mad_demo`.
On Windows, add `--config Release` to build and `-C Release` to CTest, then run `build\byte-window-error-mad\Release\byte_window_error_mad_demo.exe`.

## Expected output
```text
count=8
median=0.000000
mad=0.500000
robust_sigma=0.741300
lower_fence=-2.223900
upper_fence=2.223900
outlier_count=1
outlier_index=7 residual=30
```
