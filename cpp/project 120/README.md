# C++ Project 120 — ByteWindowErrorRunMagnitudeTrimmedMean

## Summary
Compute a trimmed mean of mean absolute residual magnitudes across maximal consecutive sign runs. Unlike Project 119's winsorization, this project excludes a configurable number of the smallest and largest derived run means from one aggregate calculation. Every run record remains available in original input order, and the result identifies retained and trimmed run indices. Input residuals are never changed.

## Example
Input residuals: `1, 2, -2, -4, 3, 6, 9, -1, -3`. Sign-run mean magnitudes are `[1.5, 3.0, 6.0, 2.0]`. With one run trimmed from each tail, sorted values are `[1.5, 2.0, 3.0, 6.0]`; retained values are `[2.0, 3.0]`, so the original mean is `3.125` and trimmed mean is `2.500`. Original-order run indices 0 and 2 are trimmed; indices 1 and 3 are retained.

## Architecture
```text
residual span -> classify sign -> extract maximal runs -> mean absolute magnitude per run
 -> rank (magnitude, original index) pairs -> trim k smallest and k largest
 -> aggregate retained means -> return all run records + retained/trimmed indices
```

## Working structure
- `include/codec/byte_window_error_run_magnitude_trimmed_mean.hpp`: public run/result records and span-based API.
- `src/byte_window_error_run_magnitude_trimmed_mean.cpp`: run extraction, deterministic ranking, trimming and aggregation.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_magnitude_trimmed_mean.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, strict warnings and CTest.

## Beginner explanation
A residual is the difference between a prediction and the observed value. Consecutive residuals with the same sign form a run. We summarize each run by its average absolute error. A few unusually small or large runs can pull an ordinary average toward one tail. A trimmed mean sorts the run summaries and ignores the same number at both ends when calculating the aggregate. The original run records are still returned; trimming does not erase or edit input data.

## Intermediate explanation
For each maximal run `R_j`, calculate `m_j = sum(abs(e_i)) / |R_j|`. Rank the `r` pairs `(m_j, j)` by magnitude and then original index for deterministic tie handling. For trim count `k`, retain sorted ranks `[k, r-k)` and compute `sum(retained m_j)/(r-2k)`. The API requires `2k < r` so at least one run remains. The zero-trim default returns the ordinary mean of all run means.

## Advanced notes
Run extraction is O(n), ranking is O(r log r), and aggregation is O(r), for O(n + r log r) time and O(r) storage. Values are widened to `long double` before absolute value so `INT_MIN` is safe. `std::invalid_argument` is thrown when a nonzero trim is requested for empty input or when trimming would remove every run. Ties are ordered by original run index. This is a run-level statistic: it weights each retained run equally, not each observation equally. Trimming is a modeling choice; preserve raw records and report the trim count. It differs from winsorization, which clamps extremes rather than excluding them from the aggregate.

## Build and run — click-by-click
Prerequisites: C++20 compiler and CMake 3.20+. No third-party dependencies.

### Windows (Visual Studio Developer PowerShell)
1. Open the repository folder in File Explorer.
2. Open Developer PowerShell for Visual Studio.
3. Run `cd 'cpp/project 120'`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\Release\byte_window_error_run_magnitude_trimmed_mean_demo.exe`.

### Linux
1. Open a terminal at the repository root.
2. Run `cd 'cpp/project 120'`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/byte_window_error_run_magnitude_trimmed_mean_demo`.

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run `cd 'cpp/project 120'`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/byte_window_error_run_magnitude_trimmed_mean_demo`.

## Expected demonstration
```text
observations=9
runs=4
trim_each_tail=1
original_mean=3.125
trimmed_mean=2.500
trimmed_run_indices=0,2
```

## Test coverage
Regression checks cover observation/run counts, run boundaries and means, original aggregate, one-per-tail trimmed aggregate, retained/trimmed indices and input-order stability, unchanged source run data, zero trim, empty input, zero-only input, single run, deterministic ties, `INT_MIN`/`INT_MAX` safety, and invalid trim requests.

## Limitations
The result gives equal weight to each retained run, regardless of run length. Observation-weighted robust statistics require a different estimator. A trim count can materially change results on small samples; report it with the aggregate. The tool does not assume trimming is appropriate for every domain.


## Verification record — 2026-12-27

- Local environment: GNU C++ 14.2.0, CMake Release, C++20, strict warnings `-Wall -Wextra -Wpedantic -Werror`.
- Configure and build succeeded. CTest passed 1/1; direct regression executable reported 26 checks passed. Demonstration output matched the example: original mean 3.125, trimmed mean 2.500, trimmed run indices 0,2.
- The first local CTest attempt exposed an incorrect tie-case expected index in the test itself. Deterministic tie-breaking is by original run index; the expected upper-tail index was corrected and the complete build/test/demo sequence was rerun successfully.
- Hosted GitHub Actions workflow `ByteWindowErrorRunMagnitudeTrimmedMean`, run ID `52050060309`, completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration and job completion all passed.
