# C++ Project 124 — ByteWindowErrorRunMagnitudeBiweightScale

## Summary

A dependency-free C++20 implementation of Tukey's biweight midvariance, applied to mean absolute magnitudes from maximal consecutive residual-sign runs. It is distinct from Project 122's MAD and Project 123's Qn pairwise-distance estimator.

## What it does

1. Classifies each integer residual as negative, zero, or positive.
2. Groups adjacent residuals with the same sign into maximal runs.
3. Computes the mean absolute residual magnitude for each run.
4. Finds the median run magnitude and its median absolute deviation (MAD).
5. Uses Tukey's bounded biweight weights to estimate scale while limiting the influence of observations outside the tuning window.

For run magnitudes `x_i`, median `M`, MAD `D`, and tuning constant `c` (default 9), define `u_i = (x_i - M)/(cD)`. Values with `|u_i| >= 1` receive zero weight. The estimator is:

```text
sqrt(n * sum((x_i-M)^2 * (1-u_i^2)^4))
------------------------------------------------
abs(sum((1-u_i^2) * (1-5*u_i^2)))
```

Only observations with `|u_i| < 1` contribute. If there are fewer than two runs, MAD is zero, or the denominator is zero, this implementation returns a scale of zero. The tuning constant must be finite and positive or `std::invalid_argument` is thrown.

## Example

Input residuals: `1, 2, -2, -4, 3, 6, 9, -1, -3`

Run magnitudes: `1.5, 3.0, 6.0, 2.0`

The profile reports 9 observations, 4 runs, median magnitude 2.500, MAD 0.750, and biweight scale approximately 1.735.

## Architecture / working structure

```text
Residual span
  -> classify signs (- / 0 / +)
  -> extract maximal adjacent runs
  -> calculate mean absolute magnitude per run
  -> median and MAD of run magnitudes
  -> bounded Tukey biweight weights
  -> numerator / denominator accumulation
  -> robust scale profile
```

- **Input/API:** `std::span<const int>` avoids copying caller input.
- **Run extractor:** one linear pass; zero is a separate sign category.
- **Run summarizer:** converts each integer to `long double` before absolute value, safely handling `INT_MIN`.
- **Robust estimator:** uses median/MAD to normalize deviations, then bounded biweight contributions.
- **Result:** preserves run start/length and reports median, MAD, and final scale.

## Beginner explanation

A scale statistic describes spread. Standard deviation can be pulled strongly by extreme observations. A robust estimator reduces that influence. Tukey's biweight uses a center and a robust preliminary scale to decide how much each observation contributes. Observations far enough from the center are assigned zero weight, so a sufficiently extreme run magnitude cannot dominate the estimate.

This program does not estimate spread directly from every residual. It first summarizes each maximal same-sign run as one mean absolute magnitude. Its final scale therefore describes variation between run-level magnitudes.

## Intermediate explanation

The median `M` is the center of run magnitudes. The MAD `D = median(|x_i-M|)` provides a robust deviation scale. Each standardized deviation is `u_i = (x_i-M)/(cD)`. The default tuning constant `c=9` defines the cutoff. Within the cutoff, the biweight polynomial smoothly decreases influence toward the boundary; outside it, the contribution is zero.

The numerator accumulates weighted squared deviations. The denominator normalizes the estimate using the corresponding biweight terms. The square root produces a scale in the same units as run magnitudes.

## Advanced details and limitations

- Runtime is `O(n + r log r)`: O(n) run extraction and O(r log r) median/MAD selection via sorting. Additional storage is O(r), where n is residual count and r is run count.
- This is an educational implementation of the biweight midvariance formula; it does not apply a separate small-sample correction.
- The default tuning constant is 9.0 and is configurable. It must be finite and greater than zero.
- A zero MAD makes standardized deviations undefined; this implementation returns zero scale rather than inventing a fallback estimate.
- A zero normalization denominator also returns zero scale; callers should interpret that as a degenerate/undefined scale case, not proof that the original residual stream is constant.
- The estimate is not a confidence interval, normality test, or outlier classification.
- The estimator describes dispersion of run-level mean absolute magnitudes, not raw residuals.
- `long double` conversion precedes absolute value to avoid signed integer overflow for `INT_MIN`.


## Verification record — 2026-12-27

- Local reconstruction used the exact committed header, implementation, demo, regression test, and CMake files fetched from this branch. A fresh GNU C++ 14.2.0 CMake Release configure/build completed with `-Wall -Wextra -Wpedantic -Werror`; CTest passed 1/1, and the demonstration printed the documented values (observations=9, runs=4, median_magnitude=2.500, mad=0.750, biweight_scale=1.735).
- The regression executable contains 14 always-active checks. The CTest target completed successfully; its test executable reports `14 checks passed`.
- Hosted GitHub Actions run [52100688571](https://github.com/saurabh224s/first-github-practice/actions/runs/52100688571), head commit `0f65f4a608a85ca93e085aac8ce0a0025766a2ac`, completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all reported success.

## API

Header: `include/codec/biweight_scale.hpp`

```cpp
codec::BiweightScaleProfile codec::estimate_run_magnitude_biweight_scale(
    std::span<const int> residuals,
    long double tuning_constant = 9.0L);
```

The result contains observation count, ordered run summaries (start, length, mean absolute magnitude), median magnitude, MAD, and biweight scale.

## Regression coverage

The always-active test executable performs 14 checks for sample run extraction and means, median/MAD, positive scale, empty input, one run, zero MAD, zero-sign grouping, `INT_MIN`/`INT_MAX`, and invalid zero/infinite tuning constants.

## Click-by-click build and run guide

Prerequisites: C++20 compiler (GCC 10+, Clang 12+, or recent MSVC) and CMake 3.20+. No third-party libraries are needed.

### Linux

1. Install GCC/Clang and CMake from your distribution package manager.
2. Open a terminal and navigate to `cpp/project 124`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/biweight_scale_demo`.

### macOS

1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake (for example, with Homebrew).
3. Open Terminal and navigate to `cpp/project 124`.
4. Run the same configure, build, test, and demo commands listed for Linux.

### Windows (Visual Studio)

1. Install Visual Studio Build Tools with **Desktop development with C++** and CMake support.
2. Open Developer PowerShell and navigate to `cpp/project 124`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `./build/Release/biweight_scale_demo.exe`.

## Local verification record — 2026-12-27

GNU C++ 14.2.0 / CMake Release build with `-Wall -Wextra -Wpedantic -Werror`: configure and compilation succeeded; CTest passed 1/1; direct test executable reported 14 checks passed. Demo output: `observations=9`, `runs=4`, `median_magnitude=2.500`, `mad=0.750`, `biweight_scale=1.735`.

Hosted GitHub Actions verification is pending until the dedicated workflow finishes.
