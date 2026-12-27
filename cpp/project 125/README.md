# C++ Project 125 — ByteWindowErrorRunMagnitudeSnScale

## Summary
A dependency-free C++20 implementation of the Sn robust scale estimator applied to mean absolute magnitudes from maximal consecutive residual-sign runs. Sn is distinct from Project 122's MAD, Project 123's Qn order statistic, and Project 124's Tukey biweight midvariance.

## What it does
1. Classifies residuals as negative, zero, or positive and groups adjacent equal signs.
2. Computes each run's mean absolute residual magnitude.
3. For each run magnitude x_i, computes the median of all |x_i-x_j|, including the self-distance zero.
4. Takes the median of those inner medians to obtain raw Sn.
5. Multiplies by 1.1926, the asymptotic normal-consistency factor.

Sn = 1.1926 * median_i(median_j(|x_i-x_j|)). This implementation intentionally omits finite-sample correction. Empty input and one-run input return zero scale.

## Example
Input: 1, 2, -2, -4, 3, 6, 9, -1, -3
Run magnitudes: 1.5, 3.0, 6.0, 2.0
Inner medians: 1.0, 1.25, 3.5, 0.75; raw Sn = 1.125; normal-consistent Sn = 1.341675.

## Architecture
std::span<const int> input -> one-pass sign-run extraction -> long-double run magnitude summaries -> pairwise absolute-distance rows -> median per row -> median of row medians -> consistency factor -> result profile.

Conversion to long double occurs before absolute value, so INT_MIN is safe. Run records preserve zero-based start and length. Inner medians are exposed to make the estimator auditable.

## Beginner explanation
A scale estimate describes spread. Standard deviation reacts strongly to extreme values. Sn is robust because it measures each observation's distance from all others, takes a median for each observation, then takes a median again. A few extreme observations therefore have limited influence.

This program applies Sn to run-level summaries, not every raw residual: each consecutive same-sign segment contributes one mean absolute magnitude.

## Intermediate explanation
For each i, form d_ij=|x_i-x_j| for all j, including j=i. Let m_i=median_j(d_ij). Raw Sn is median_i(m_i). Multiplying by 1.1926 gives asymptotic consistency under a normal model. The median helper sorts a copy and averages the middle values for even cardinality using split halves to reduce overflow risk.

## Advanced details and limitations
- Runtime O(n + r^2 log r), where n is residual count and r is the number of sign runs. Peak working storage is O(r) beyond the returned profile because one distance row is built at a time.
- This implementation is straightforward and auditable, not the optimized O(r log r) selection algorithm.
- No finite-sample correction is applied.
- 1.1926 is an asymptotic normal-consistency factor, not a guarantee of normality.
- The estimate measures dispersion among run-level mean absolute magnitudes, not raw residual dispersion.
- Ties and zero distances are retained as required by the median definition.

## Build and run (click-by-click)
Prerequisites: C++20 compiler and CMake 3.20+. No third-party packages.

### Linux
1. Install GCC or Clang and CMake using your distribution package manager.
2. Open a terminal and cd into cpp/project 125.
3. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
4. Build: cmake --build build --parallel.
5. Test: ctest --test-dir build --output-on-failure.
6. Run: ./build/sn_scale_demo.

### macOS
1. Install Xcode Command Line Tools: xcode-select --install.
2. Install CMake (for example, using Homebrew).
3. Open Terminal and navigate to cpp/project 125.
4. Run the configure, build, test, and demo commands from Linux.

### Windows (Visual Studio)
1. Install Visual Studio Build Tools with Desktop development with C++ and CMake support.
2. Open Developer PowerShell and navigate to cpp/project 125.
3. Configure: cmake -S . -B build.
4. Build: cmake --build build --config Release.
5. Test: ctest --test-dir build -C Release --output-on-failure.
6. Run: ./build/Release/sn_scale_demo.exe.

## Regression coverage
19 always-active checks cover observation count, run boundaries and means, each inner median, raw/scaled Sn, empty input, one run, all-zero input, integer extremes, and zero spread.

## Local verification — 2026-12-27
GNU C++ 14.2.0, CMake Release: configuration and compilation succeeded with -Wall -Wextra -Wpedantic -Werror. CTest passed 1/1; direct test executable reported 19 checks passed. Demo output: observations=9, runs=4, raw_sn=1.125000, normal_consistent_sn=1.341675.

## Hosted verification — 2026-12-27
Corrected GitHub Actions run #4 (ID 52115475681; head commit b4c02135336f8dbfdfff1534a538e9c2517feab2) completed successfully. Inspected job build-test-demo: checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all reported success. The initial run #1 (52115340032) had passed build and tests but failed its demo command because the unquoted directory path contained a space; the workflow correction changes into the quoted project directory before running the demo.

Project 125 is complete. Project 126 has not started.
