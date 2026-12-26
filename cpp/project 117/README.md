# C++ Project 117 — ByteWindowErrorRunMagnitudeQuantiles

## Summary
Summarize the distribution of mean absolute residual magnitudes per maximal consecutive sign run. Negative, zero and positive residuals form separate runs. The API returns sorted run means, minimum, median, nearest-rank p90/p95 and maximum.

## Example
Input: `1, 2, -2, -4, 3, 6, 9, -1, -3`. Run means: `1.5, 3, 6, 2`; sorted: `1.5, 2, 3, 6`. Thus minimum=1.5, median=2.5, p90=6, p95=6, maximum=6.

## Architecture
```text
residual span -> classify signs -> split maximal runs -> calculate each run mean absolute magnitude -> sort -> median/nearest-rank percentiles -> summary
```

## Working structure
- `include/codec/byte_window_error_run_magnitude_quantiles.hpp`: result type and public API.
- `src/byte_window_error_run_magnitude_quantiles.cpp`: run extraction and distribution statistics.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_magnitude_quantiles.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, strict warnings and CTest.

## Beginner explanation
A residual is prediction error. Consecutive residuals with the same sign form a run. The program calculates the average absolute error inside each run, then describes how those run averages are distributed. The median is the middle value. A p90 value is the nearest observed threshold at the 90th percentile.

## Intermediate explanation
For each maximal sign-constant interval [a,b), compute m=sum(abs(e[i]))/(b-a). Sort the r values m. For even r, median is the mean of the two central values. Percentiles use nearest rank: one-based rank=ceil(p*r). This convention is explicit and avoids interpolation.

## Advanced notes
Run extraction is O(n), sorting r run means is O(r log r), total time O(n+r log r), output storage O(r). Convert to long double before fabs to safely handle INT_MIN. Empty input returns zero scalar values and an empty vector. Zero is its own sign category. Percentile definitions vary; this project deliberately uses nearest rank.

## Build and run — click-by-click
Prerequisites: C++20 compiler and CMake 3.20+; no third-party dependencies.
### Windows (Visual Studio Developer PowerShell)
1. Open the repository in File Explorer.
2. Launch Developer PowerShell for VS.
3. Change directory to `cpp/project 117`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\\Release\\byte_window_error_run_magnitude_quantiles_demo.exe`.
### Linux
1. Open a terminal at the repository root.
2. Run `cd 'cpp/project 117'`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/byte_window_error_run_magnitude_quantiles_demo`.
### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run `cd 'cpp/project 117'`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/byte_window_error_run_magnitude_quantiles_demo`.

## Expected demonstration
```text
observations=9
runs=4
minimum=1.500
median=2.500
p90=6.000
p95=6.000
maximum=6.000
```

## Test coverage
Checks counts, sorting, min/median/p90/p95/max, empty input, single run, zero-only input, alternating signs, odd/even medians and extreme signed integers.

## Limitations
Descriptive statistics only, not confidence intervals or forecasts. Nearest-rank percentiles are discrete for small samples. Statistics apply to per-run means, not individual residuals.
