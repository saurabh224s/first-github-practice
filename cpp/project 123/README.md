# C++ Project 123 — ByteWindowErrorRunMagnitudeQnScale

## Summary

A dependency-free C++20 implementation of the Qn robust scale estimator applied to mean absolute magnitudes of maximal consecutive residual-sign runs. This is intentionally distinct from Project 122's median absolute deviation (MAD): Qn is built from pairwise distances and an order statistic rather than deviations from a median.

## What the program does

Given an integer residual sequence, the program groups adjacent values by sign (negative, zero, positive). Each maximal run is summarized by its mean absolute magnitude. It then computes all pairwise absolute differences between those run summaries, selects the Qn order statistic, and applies the asymptotic Gaussian consistency factor 2.2219.

For example:

```text
residuals:       1, 2, -2, -4, 3, 6, 9, -1, -3
run magnitudes:  1.5, 3.0, 6.0, 2.0
pair distances:  1.5, 4.5, 0.5, 3.0, 1.0, 4.0
sorted:          0.5, 1.0, 1.5, 3.0, 4.0, 4.5
```

There are r=4 runs. Let h=floor(r/2)+1 and k=choose(h,2). Here h=3 and k=3, so the selected distance is 1.5. The asymptotic Qn scale is 2.2219 × 1.5 = 3.33285 (displayed as 3.333).

## Architecture / working structure

1. **Input layer:** a read-only `std::span<const int>` avoids copying the caller's residual sequence.
2. **Run extractor:** a single pass finds maximal adjacent groups with the same sign. Zero is its own sign class.
3. **Run summarizer:** values are converted to `long double` before taking absolute value, so `INT_MIN` is handled safely. Each run stores its start index, length, and mean absolute magnitude.
4. **Pair-distance stage:** for every i<j, calculate `abs(x[i]-x[j])` from the run magnitudes.
5. **Order-statistic stage:** sort the pair distances and select the one-based Qn rank.
6. **Result stage:** return the run metadata, pair count, selected rank, raw Qn, and scaled robust estimate.

```text
Residual span
  -> maximal sign runs
  -> run mean absolute magnitudes
  -> all pairwise absolute distances
  -> sorted distance order statistic
  -> multiply by 2.2219
  -> Qn scale profile
```

## Beginner explanation

A scale estimate describes how spread out a set of measurements is. The ordinary standard deviation can be strongly affected by extreme observations. MAD is one robust alternative: it measures the median distance from a central median.

Qn takes a different route. It measures distances between every pair of observations and chooses a low-ranked pairwise distance. Because the selected rank is determined by the sample size rather than by the largest values, a small number of extreme observations has limited influence.

This project first turns a residual stream into one magnitude per consecutive sign run. It estimates the spread of those run magnitudes, not the spread of every raw residual independently. That distinction matters when interpreting the result.

## Intermediate explanation

For run magnitudes x_1,...,x_r, form d_ij=|x_i-x_j| for all i<j. Let h=floor(r/2)+1 and k=h(h-1)/2. The raw estimator is the k-th smallest pairwise distance (one-based indexing). The returned asymptotic Gaussian-consistent estimate is 2.2219 times the raw estimator.

When fewer than two runs exist, there are no pairwise distances; this implementation returns zero raw and scaled estimates and reports rank/count as zero. Identical run magnitudes correctly produce a zero scale.

## Advanced details and limitations

- The implementation uses the asymptotic consistency constant 2.2219 and intentionally does not apply finite-sample corrections. For small samples, this distinction should be stated when comparing against statistical packages that apply correction factors.
- This is an educational reference implementation. Pair construction is O(r²) in time and memory, followed by O(r² log r) sorting. Total time is O(n + r² log r), with O(r²) additional storage, where n is the residual count and r the number of sign runs.
- Large run counts require a more memory-efficient selection algorithm or a specialized Qn implementation.
- The estimate is not a confidence interval, normality test, or outlier label.
- The statistic describes dispersion of run-level mean absolute magnitudes. It does not directly estimate raw residual dispersion.
- Conversion to `long double` occurs before absolute value to avoid signed integer overflow at `INT_MIN`.

## API and result fields

Public API: `codec::estimate_run_magnitude_qn_scale(std::span<const int>)`.

The returned profile includes:
- `observation_count`: number of input residuals.
- `runs`: start index, length, and mean absolute magnitude for each maximal sign run.
- `pairwise_distance_count`: number of generated pairs.
- `order_statistic_rank`: selected one-based rank (zero when there are fewer than two runs).
- `raw_qn`: selected unscaled pairwise distance.
- `robust_scale`: `2.2219 * raw_qn`.

## Regression coverage

The always-active test executable contains 18 checks covering:
- sample observation and run counts;
- exact run means and run order;
- pairwise distance count and selected rank;
- known raw and scaled Qn values;
- two-run input;
- zero dispersion from equal run magnitudes;
- one-run and empty input;
- zero-only input;
- `INT_MIN` and `INT_MAX` handling.

## Click-by-click build and run guide

Prerequisites: a C++20 compiler (GCC 10+, Clang 12+, or recent MSVC) and CMake 3.20+. No third-party package is required.

### Linux

1. Install a C++ compiler and CMake using your distribution's package manager.
2. Open Terminal.
3. Change directory to `cpp/project 123`.
4. Configure a Release build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Compile: `cmake --build build --parallel`.
6. Run tests: `ctest --test-dir build --output-on-failure`.
7. Run the example: `./build/byte_window_error_run_magnitude_qn_scale_demo`.

### macOS

1. Install Xcode Command Line Tools with `xcode-select --install`.
2. Install CMake (for example, with Homebrew).
3. Open Terminal and change directory to `cpp/project 123`.
4. Run the same configure, build, CTest, and demonstration commands listed for Linux.

### Windows (Visual Studio)

1. Install Visual Studio Build Tools with **Desktop development with C++** and CMake support.
2. Open Developer PowerShell.
3. Change directory to `cpp/project 123`.
4. Configure: `cmake -S . -B build`.
5. Build: `cmake --build build --config Release`.
6. Test: `ctest --test-dir build -C Release --output-on-failure`.
7. Run: `./build/Release/byte_window_error_run_magnitude_qn_scale_demo.exe`.

## Verification record — 2026-12-27

- Reconstructed the exact committed source, header, test, demo, and CMake contents from the branch after a fresh Git clone attempt failed because this execution environment could not resolve github.com.
- GNU C++ 14.2.0, CMake Release configuration, strict warning flags `-Wall -Wextra -Wpedantic -Werror): configure and build succeeded.
- CTest: 1/1 passed; direct regression executable: 18 checks passed.
- Demo: observations=9, runs=4, pairwise_distances=6, order_statistic_rank=3, raw_qn=1.500, robust_scale=3.333.
- Hosted GitHub Actions run #10 (ID 52087970806) completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed. The job's individual step summaries were inspected.

## CI

The dedicated workflow is `.github/workflows/qn-scale123.yml`. It runs in the project directory to avoid shell path issues caused by the space in the directory name.
