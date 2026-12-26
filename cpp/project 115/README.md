# Project 115 — ByteWindowErrorRunMagnitudeCorrelation

A dependency-free C++20 library that measures the Pearson correlation between (a) the length of each maximal residual-sign run and (b) that run's mean absolute residual magnitude. It answers whether longer stretches of errors tend to have larger or smaller average magnitudes.

## Example and summary

Residuals `1, 2, -2, -4, 3, 6, 9, -1, -3` form four sign runs:

| Run | Residuals | Length | Mean absolute magnitude |
|---:|---|---:|---:|
| 1 | 1, 2 | 2 | 1.5 |
| 2 | -2, -4 | 2 | 3.0 |
| 3 | 3, 6, 9 | 3 | 6.0 |
| 4 | -1, -3 | 2 | 2.0 |

The Pearson correlation across the four `(length, mean magnitude)` pairs is approximately `0.950933`.

## Architecture / working structure

```text
cpp/project 115/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_window_error_run_magnitude_correlation.hpp
├── src/
│   ├── byte_window_error_run_magnitude_correlation.cpp
│   └── main.cpp
└── tests/test_byte_window_error_run_magnitude_correlation.cpp
```

1. Classify each residual as negative, zero, or positive.
2. Split the sequence at sign changes; zeros form their own category.
3. For every run, calculate its observation count and mean absolute residual magnitude.
4. Treat run lengths as x and per-run mean magnitudes as y.
5. Calculate Pearson correlation over the run-level pairs.
6. If fewer than two runs exist, or either variable has zero variance, return `defined=false` rather than inventing a coefficient.

## Beginner explanation

A residual is the difference between an observed value and a prediction. Consecutive residuals with the same sign form a run. For each run, the program records how many values it contains and how large the errors are on average (ignoring sign). It then checks whether long runs tend to have large average errors. A positive result means the two quantities generally rise together; a negative result means longer runs tend to have smaller average magnitudes. Correlation does not prove cause and effect.

## Intermediate explanation

For run j, let `L_j` be its length and `M_j = (sum_i |r_i|) / L_j` be its mean absolute residual magnitude. The reported coefficient is the Pearson correlation of vectors `L` and `M`:

`rho = sum((L_j - mean(L)) * (M_j - mean(M))) / sqrt(sum((L_j-mean(L))^2) * sum((M_j-mean(M))^2))`.

The implementation uses `long double` for intermediate magnitude sums and correlation accumulators. It converts each `int` to `long double` before taking the absolute value, so `INT_MIN` is handled without signed-integer overflow.

## Advanced notes and limitations

- Run extraction and aggregation are O(n) time; correlation is O(r); total O(n) time and O(r) storage for n observations and r runs.
- Each run has equal weight in the Pearson calculation, regardless of its number of observations. This is a run-level statistic, not an observation-weighted correlation.
- Residual sign is used only to define run boundaries; sign itself is not correlated with magnitude.
- Zero is a separate sign class and therefore adjacent zeros form one run.
- Empty input, one run, constant run lengths, or constant per-run mean magnitudes produce `defined=false` and coefficient 0 as a placeholder. Always inspect `defined` before using the coefficient.
- The result is descriptive, not a hypothesis test and not evidence of causality.

## Public API

```cpp
codec::ErrorRunMagnitudeCorrelation analyze_error_run_magnitude_correlation(
    std::span<const int> residuals);
```

The result contains `observation_count`, `run_count`, `coefficient`, and `defined`.

## Click-by-click run guide

Prerequisites: a C++20 compiler and CMake 3.20+. GCC, Clang, MSVC Build Tools, and CMake are free to use; CMake and GCC/Clang are open source.

### Linux (Ubuntu/Debian)

1. Open Terminal.
2. Install tools: `sudo apt update && sudo apt install build-essential cmake git`.
3. Clone the repository: `git clone https://github.com/saurabh224s/first-github-practice.git`.
4. Enter the project: `cd 'first-github-practice/cpp/project 115'`.
5. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
6. Build: `cmake --build build --parallel`.
7. Test: `ctest --test-dir build --output-on-failure`.
8. Run: `./build/byte_window_error_run_magnitude_correlation_demo`.

### macOS

1. Install Xcode Command Line Tools: `xcode-select --install`.
2. Install CMake (for example, `brew install cmake`).
3. Clone the repository and open Terminal in `cpp/project 115`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/byte_window_error_run_magnitude_correlation_demo`.

### Windows

1. Install Visual Studio Build Tools with **Desktop development with C++** and install CMake 3.20+.
2. Open Developer PowerShell.
3. Clone the repository and change directory to `cpp/project 115`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --config Release`.
6. Test: `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\Release\byte_window_error_run_magnitude_correlation_demo.exe` (the exact output directory can vary by generator).

## Expected demo output

```text
observations=9
runs=4
defined=true
run_length_mean_magnitude_correlation=0.950933
```

## Regression coverage

18 always-active assertions cover empty input, one run, insufficient run count, known correlation, perfect positive correlation, constant run lengths, zero as its own sign class, and `INT_MIN` magnitude safety.
