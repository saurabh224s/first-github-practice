# C++ Project 100 — ByteWindowKurtosis

## Summary

Compute the population fourth central moment and Fisher excess kurtosis for an unsigned-byte window. This is a C++20, standard-library-only project. It builds on the occurrence index from Project 89 and the 256-bin frequency histogram from Project 94.

For the sample bytes `0 0 0 1`, the result is count=4, mean=0.25, population variance=0.1875, fourth central moment=0.08203125, and excess kurtosis approximately -0.666667.

## Architecture and working structure

```text
Input byte sequence
  -> Project 89: BytePositionIndex
  -> Project 94: 256-bin frequency histogram for [begin, end)
  -> weighted mean
  -> second pass: sum frequency * (byte - mean)^2 and ^4
  -> population variance and fourth central moment
  -> Fisher excess kurtosis = m4 / (m2 * m2) - 3
  -> ByteWindowKurtosis result
```

- `include/codec/byte_window_kurtosis.hpp`: result structure and public API.
- `src/byte_window_kurtosis.cpp`: frequency-based central-moment calculation.
- `src/main.cpp`: deterministic runnable demonstration.
- `tests/test_byte_window_kurtosis.cpp`: always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, test executable, and CTest registration.
- `.github/workflows/byte-window-kurtosis.yml`: hosted Release build and test.

## Beginner explanation

Kurtosis describes how heavy or light a distribution's tails are compared with a normal distribution. This project reports **excess kurtosis**: zero is the normal-distribution reference, positive values indicate relatively heavier tails, and negative values indicate relatively lighter tails. It is not a direct measure of whether a histogram looks tall or short.

The input is treated as unsigned byte values from 0 through 255. A caller chooses a half-open range `[begin, end)`, meaning begin is included and end is excluded. The program counts the byte values in that range and computes the statistic.

## Intermediate explanation

For N observations and mean μ, define the population central moments:

- `m2 = sum((x - μ)^2) / N`
- `m4 = sum((x - μ)^4) / N`

The returned Fisher excess kurtosis is `m4 / (m2 * m2) - 3`. Subtracting 3 makes the normal-distribution reference value zero. This is the population form, not a finite-sample bias-corrected estimator.

The implementation uses the frequency of each of the 256 possible byte values, so repeated observations are weighted by their count. It performs two passes over that bounded value domain: one for count and mean, another for the second and fourth central sums.

## Advanced explanation

Accumulation uses `long double`. Central moments are computed from deviations around the mean rather than by subtracting large raw-power sums, reducing cancellation risk. The result fields are converted to `double` at the API boundary.

For a constant or singleton window, variance is zero and standardized excess kurtosis is mathematically undefined. The API represents that coefficient as an empty `std::optional<double>`; it does not invent a numeric sentinel. Empty, reversed, or data-free windows return an empty optional result. Project 94's histogram treats positions beyond the indexed input as absent, so a partially out-of-range end naturally clamps to available observations.

Complexity:
- Build the Project 89 occurrence index: O(n).
- Obtain the 256-bin window histogram: O(256 log(n + 1)).
- Calculate moments: O(256).
- Additional query storage: O(256) for the histogram; the calculation itself uses O(1) scalar storage.

## API

```cpp
std::optional<ByteWindowKurtosis> byte_kurtosis_in_window(
    const BytePositionIndex& index,
    std::size_t begin,
    std::size_t end);
```

The result contains `count`, `mean`, `population_variance`, `population_fourth_central_moment`, and optional `standardized_excess_kurtosis`.

## Click-by-click run guide

Prerequisites: a C++20 compiler and CMake 3.20 or newer. Free toolchain choices include GCC, Clang, CMake, and Visual Studio Community.

### Linux

1. Install GCC or Clang and CMake using your distribution's package manager.
2. Open a terminal at the repository root.
3. Configure: `cmake -S "cpp/project 100" -B build/byte-window-kurtosis -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/byte-window-kurtosis --parallel`.
5. Test: `ctest --test-dir build/byte-window-kurtosis --output-on-failure`.
6. Run: `./build/byte-window-kurtosis/byte_window_kurtosis_demo`.

### macOS

1. Install Xcode Command Line Tools with `xcode-select --install` and install CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands from the Linux section.
4. Run `./build/byte-window-kurtosis/byte_window_kurtosis_demo`.

### Windows / Visual Studio

1. Install Visual Studio Community with the **Desktop development with C++** workload and CMake support.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 100" -B build/byte-window-kurtosis -A x64`.
4. Build: `cmake --build build/byte-window-kurtosis --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-kurtosis -C Release --output-on-failure`.
6. Run: `build\byte-window-kurtosis\Release\byte_window_kurtosis_demo.exe`.

## Regression coverage

The always-active test executable checks:
- Symmetric four-value distribution and exact fourth moment.
- Positive-tail example `0 0 0 1`.
- Two-level distribution spanning byte values 0 and 255.
- Constant and singleton windows, including undefined coefficients.
- Partial windows, clamped ends, empty, reversed, and out-of-range windows.
- Translation invariance and unsigned-byte extremes.
- Empty input.

The executable prints its actual number of checks; CTest returns a failing exit status if any assertion fails.

## Verification status

GitHub Actions ByteWindowKurtosis CI run #1 (ID 51856573447, workflow commit 6e52d8dfb13e30dc84da571f53e778b3f466630e) completed successfully on 2026-12-26. The hosted runner used GNU C++ 15.2.0 and completed Release CMake configuration, strict-warning compilation, CTest 1/1, and the demonstration. The demonstration printed:

```text
count=4 mean=0.250000 population_variance=0.187500 fourth_central_moment=0.082031 excess_kurtosis=-0.666667
```

The always-active regression executable contains 28 checks and CTest reported the regression test passed. This is hosted verification; no separate local build or test result is claimed.

## Status

Project 100 is complete: reusable source, public API, demo, CMake, 28 regression checks, architecture, beginner-to-advanced explanation, platform run guide, and successful hosted verification are committed. Project 101 has not started.
