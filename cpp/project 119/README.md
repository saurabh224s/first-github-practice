# C++ Project 119 — ByteWindowErrorRunMagnitudeWinsorization

## Summary
Winsorize the mean absolute residual magnitude of each maximal consecutive sign run. The tool uses the same nearest-rank quartile convention and 1.5×IQR fences as Project 118, but instead of merely flagging extreme run means, it clamps values below/above the fences to the corresponding fence. Original and adjusted values are both retained, along with per-run clamp flags and aggregate means. Input residuals and run boundaries are never modified.

## Example
Input: `1, 2, -2, -4, 3, 6, 9, -1, -3`. Run mean magnitudes are `1.5, 3, 6, 2`. Sorted values are `1.5, 2, 3, 6`; nearest-rank Q1=1.5 and Q3=3, so IQR=1.5 and fences are -0.75 and 5.25. The run with mean 6 is winsorized to 5.25. The original mean of run means is 3.125; the adjusted mean is 2.9375.

## Architecture
```text
residual span -> classify negative/zero/positive -> extract maximal runs
 -> mean absolute magnitude per run -> sort copy -> nearest-rank Q1/Q3
 -> 1.5*IQR fences -> clamp run means only -> aggregate before/after statistics
```

## Working structure
- `include/codec/byte_window_error_run_magnitude_winsorization.hpp`: public run/result types and API.
- `src/byte_window_error_run_magnitude_winsorization.cpp`: run extraction, quartiles, fences and clamping.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_magnitude_winsorization.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, strict warnings and CTest.

## Beginner explanation
A residual is a prediction error. Consecutive residuals with the same sign form a run. Each run gets an average absolute magnitude. Extreme run averages can dominate an overall average. Winsorization reduces their influence by replacing values beyond statistical fences with the nearest fence. Unlike deleting an outlier, it keeps every run in the dataset. The raw residual input is not changed.

## Intermediate explanation
For each maximal sign-constant run, calculate `m = sum(abs(e[i])) / run_length`. Sort a copy of the r run means. Quartiles use nearest rank `rank(p)=ceil(p*r)` (one-based). Compute `IQR=Q3-Q1`, `lower=Q1-1.5*IQR`, `upper=Q3+1.5*IQR`. For each original-order run mean m, the winsorized value is `min(max(m, lower), upper)`. The result retains both values and whether clamping occurred. Aggregate original and winsorized means are reported separately.

## Advanced notes
Run extraction is O(n), sorting is O(r log r), and clamping/aggregation is O(r), giving O(n+r log r) time and O(r) storage. Convert each `int` to `long double` before `fabs` so `INT_MIN` is safe. Empty input returns empty results and zero aggregates. With nearest-rank quartiles, small samples can have coarse fences; conventions vary across libraries. Winsorization is a robustification choice, not a universally correct treatment: preserve raw values and document the rule used. The API does not mutate or discard observations.

## Build and run — click-by-click
Prerequisites: C++20 compiler and CMake 3.20+. No third-party dependencies.
### Windows (Visual Studio Developer PowerShell)
1. Open the repository folder in File Explorer.
2. Open Developer PowerShell for Visual Studio.
3. Run `cd 'cpp/project 119'`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\Release\byte_window_error_run_magnitude_winsorization_demo.exe`.
### Linux
1. Open a terminal at the repository root.
2. Run `cd 'cpp/project 119'`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/byte_window_error_run_magnitude_winsorization_demo`.
### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run `cd 'cpp/project 119'`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/byte_window_error_run_magnitude_winsorization_demo`.

## Expected demonstration
```text
observations=9
runs=4
q1=1.500
q3=3.000
lower_fence=-0.750
upper_fence=5.250
original_mean=3.125
winsorized_mean=2.938
upper_clamped=1
```

## Test coverage
The regression suite checks observation/run counts, run boundaries and means, nearest-rank quartiles, IQR, both fences, original and adjusted aggregate means, upper clamp count, clamp flags, unchanged inliers, empty input, zero-only input, a single run, alternating signs, and `INT_MIN`/`INT_MAX` safety.

## Limitations
The quartile convention affects fence placement, particularly for small samples. Winsorization changes derived run-level statistics, not the source observations. The method can hide meaningful extremes if used without domain context; retain raw values and report both original and adjusted results.
