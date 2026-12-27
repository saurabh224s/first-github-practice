# C++ Project 118 — ByteWindowErrorRunMagnitudeOutliers

## Summary
Detect unusually large or small mean absolute residual magnitudes across maximal consecutive sign runs using Tukey's 1.5×IQR fences. Negative, zero and positive residuals are distinct sign classes. The result retains each run's start index, length and mean magnitude, sorted magnitudes, quartiles, IQR, fences and outlier run indices.

## Example
Input: `1, 2, -2, -4, 3, 6, 9, -1, -3`. Run mean magnitudes in input order are `1.5, 3, 6, 2`; sorted values are `1.5, 2, 3, 6`. With nearest-rank quartiles Q1=1.5 and Q3=3, IQR=1.5, fences are -0.75 and 5.25. Run index 2 (mean magnitude 6) is flagged as an upper outlier.

## Architecture
```text
residual span -> classify signs -> extract maximal runs -> compute run mean magnitudes
 -> sort magnitudes -> nearest-rank Q1/Q3 -> IQR -> Tukey fences
 -> map fence violations back to original run indices
```

## Working structure
- `include/codec/byte_window_error_run_magnitude_outliers.hpp`: public run/result structures and API.
- `src/byte_window_error_run_magnitude_outliers.cpp`: run extraction, quartiles, fences and outlier mapping.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_magnitude_outliers.cpp`: always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, strict warnings and CTest.

## Beginner explanation
A residual is a prediction error. Consecutive errors with the same sign form a run. We calculate the average absolute error for each run. The interquartile range (IQR) measures the spread of the middle half of those run averages. Tukey fences extend 1.5 IQR below Q1 and above Q3. A run outside those fences is flagged for review; it is not automatically an error in the data.

## Intermediate explanation
For each maximal sign-constant interval, calculate m = sum(abs(e[i])) / run_length. Sort the r run means. Quartiles use nearest rank: rank(p)=ceil(p*r), one-based. IQR=Q3-Q1; lower fence=Q1-1.5*IQR; upper fence=Q3+1.5*IQR. Outlier comparisons are strict (< lower or > upper), and returned indices address the unsorted run list.

## Advanced notes
Run extraction is O(n), sorting is O(r log r), and mapping is O(r), for O(n+r log r) total time. Stored run details and sorted magnitudes require O(r) memory. Convert each int to long double before absolute value to handle INT_MIN safely. Empty input returns empty collections and zero-valued summary fields. Nearest-rank quartiles are intentionally discrete and can be coarse for small r; quartile conventions differ among statistical packages. Tukey flags are exploratory diagnostics, not proof of bad observations and not a substitute for domain review.

## Build and run — click-by-click
Prerequisites: a C++20 compiler and CMake 3.20+. No external libraries are required.
### Windows (Visual Studio Developer PowerShell)
1. Open the repository in File Explorer.
2. Launch Developer PowerShell for Visual Studio.
3. Change directory to `cpp/project 118`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\Release\byte_window_error_run_magnitude_outliers_demo.exe`.
### Linux
1. Open a terminal at the repository root.
2. Run `cd 'cpp/project 118'`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/byte_window_error_run_magnitude_outliers_demo`.
### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run `cd 'cpp/project 118'`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/byte_window_error_run_magnitude_outliers_demo`.

## Expected demonstration
```text
observations=9
runs=4
q1=1.500
q3=3.000
iqr=1.500
lower_fence=-0.750
upper_fence=5.250
outlier_runs=2
```

## Test coverage
The regression suite checks run boundaries, run lengths and means, quartiles, IQR, both fences, mapping to original run indices, empty input, zero-only input, a single run, zero-IQR data, alternating signs, and INT_MIN safety.

## Limitations
Outlier status depends on the selected quartile convention and 1.5×IQR rule. Small samples have coarse quartiles. The result is a screening aid; domain context is required before removing or changing data.
