# Project 114 — ByteWindowErrorRunAutocorrelation

A dependency-free C++20 library and demonstration that measures lagged Pearson autocorrelation in the lengths of consecutive residual-sign runs. Each residual is classified as negative, zero, or positive; adjacent equal classifications form one maximal run.

## What it answers

Do long or short residual-sign runs tend to be followed, one run later (or at another selected lag), by runs of a similar or opposite length? Positive correlation indicates aligned high/low run lengths; negative correlation indicates an inverse relationship. This is descriptive, not causal.

Example residuals `-2, -1, +3, -5, -5, +6, +6, +6, 0, +7, +7` produce run lengths `[2, 1, 2, 3, 1, 2]`. At lag 1 the demo compares `[2,1,2,3,1]` with `[1,2,3,1,2]`.

## Features

- Reusable C++20 API accepting `std::span<const int>` and a lag.
- Maximal run extraction; zero is its own sign class.
- Lag-zero identity coefficient of 1 for any non-empty run series.
- Explicit `defined` flag for insufficient pairs or zero variance. Undefined coefficient remains 0 but must not be interpreted as measured correlation.
- Floating-point result clamped to `[-1,1]`.
- CMake, CTest, demo, and 20 always-active regression assertions; no third-party dependencies.

## Architecture / working structure

```text
cpp/project 114/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_window_error_run_autocorrelation.hpp
├── src/
│   ├── byte_window_error_run_autocorrelation.cpp
│   └── main.cpp
└── tests/test_byte_window_error_run_autocorrelation.cpp
```

1. Convert residuals to signs -1, 0, +1.
2. Extract maximal consecutive runs and their lengths.
3. For run-length series L and lag k, align x[i]=L[i] with y[i]=L[i+k].
4. Calculate the means, covariance numerator, and both sums of squared deviations.
5. Return counts, lag, coefficient, and whether the coefficient is defined.

## Beginner explanation

Think of each run as how long prediction error keeps the same direction. The program turns the residual list into run durations, then compares the duration list with a shifted copy. This reveals whether run sizes tend to repeat or reverse at the selected distance.

## Intermediate explanation

For m runs and lag k, define x_i=L_i and y_i=L_(i+k), for i=0..m-k-1. Pearson correlation is calculated from the two aligned means. Positive lag requires at least two pairs and non-zero variance in both aligned slices. Lag zero is defined as 1 for a non-empty series. Empty input, out-of-range lag, insufficient pairs, and constant aligned slices are marked undefined.

## Advanced notes

- Run extraction O(n) time and O(r) storage; correlation O(r-k); total O(n) time and O(r) storage.
- Uses double precision and clamps tiny roundoff excursions.
- This is Pearson correlation of independently centered aligned slices. It is not necessarily the biased/unbiased time-series ACF estimator using one global mean; state the convention when comparing statistical packages.
- Residual magnitudes are discarded after sign classification.
- Zero is a separate sign category.
- A coefficient is not a significance test or evidence of causation.

## Public API

```cpp
codec::ErrorRunAutocorrelation analyze_error_run_autocorrelation(
    std::span<const int> residuals, std::size_t lag);
```

The result contains observation_count, run_count, lag, coefficient, and defined. Check defined before interpreting a positive-lag coefficient.

## Click-by-click run guide

Prerequisites: a C++20 compiler (GCC 10+, Clang 12+, recent MSVC) and CMake 3.20+. GCC/Clang and CMake are free/open-source.

### Windows

1. Install Visual Studio Build Tools with Desktop development with C++, or LLVM/MinGW-w64; install CMake 3.20+.
2. Open Developer PowerShell.
3. Change directory to the repository's `cpp/project 114` folder.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\\Release\\byte_window_error_run_autocorrelation_demo.exe` (single-configuration generators may place it directly in build).

### macOS

1. Install Xcode Command Line Tools: `xcode-select --install`.
2. Install CMake (for example, `brew install cmake`).
3. Open Terminal and enter `cpp/project 114`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/byte_window_error_run_autocorrelation_demo`.

### Linux (Ubuntu/Debian)

1. Open Terminal.
2. Install tools: `sudo apt update && sudo apt install build-essential cmake git`.
3. Clone the repository and enter `cpp/project 114`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/byte_window_error_run_autocorrelation_demo`.

## Expected demo output

```text
observations=11
runs=6
lag=1
defined=true
correlation=-0.428571
```

## Test coverage

20 always-active assertions cover empty input, lag zero, single run, constant unit runs, a known varying sample, constant lengths, insufficient pairs, lag equal to or greater than run count, and zero as a separate sign class.
