# C++ Project 101 — ByteWindowJarqueBera

## Summary

Compute the Jarque–Bera (JB) normality diagnostic for an unsigned-byte window. The project combines the population standardized skewness from Project 99 and Fisher excess kurtosis from Project 100. It is C++20 and uses only the standard library.

For the demonstration input `0 0 0 1`, the implementation reports skewness about 1.154701, excess kurtosis about -0.666667, JB about 0.962963, and the asymptotic chi-square(2) upper-tail probability about 0.6179.

## Architecture and working structure

```text
BytePositionIndex (Project 89)
  -> ByteWindowSkewness (Project 99)
  -> ByteWindowKurtosis (Project 100)
  -> JB = n / 6 * (S*S + K*K/4)
  -> asymptotic df=2 upper-tail probability exp(-JB/2)
  -> ByteWindowJarqueBera result
```

- `include/codec/byte_window_jarque_bera.hpp`: public result and API.
- `src/byte_window_jarque_bera.cpp`: combines the two established moment estimators.
- `src/main.cpp`: deterministic sample demonstration.
- `tests/test_byte_window_jarque_bera.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 build and CTest registration.
- `.github/workflows/byte-window-jarque-bera.yml`: hosted Release build and regression workflow.

## Beginner explanation

The Jarque–Bera statistic is a compact check of how far a sample's shape departs from the skewness and kurtosis expected under a normal distribution. Skewness measures asymmetry. Excess kurtosis measures tail weight relative to the normal reference. The statistic combines both into one non-negative number: larger values indicate a stronger departure according to this diagnostic.

This project treats each input item as an unsigned byte (0–255). A caller selects a half-open interval `[begin, end)`: include begin and exclude end.

## Intermediate explanation

Let `n` be the number of observations, `S` the population standardized skewness, and `K` the Fisher population excess kurtosis. The statistic is:

```text
JB = (n / 6) * (S^2 + K^2 / 4)
```

Under the null hypothesis and suitable large-sample conditions, JB is approximately chi-square distributed with two degrees of freedom. For two degrees of freedom, the asymptotic upper-tail probability is `exp(-JB/2)`.

The implementation reuses Project 99 and Project 100 rather than duplicating moment calculations. Those projects use the 256-bin frequency histogram and central moments. The window query therefore remains bounded by the byte alphabet after the position index is built.

## Advanced explanation and limitations

This implementation deliberately uses the population standardized moments already defined by Projects 99 and 100. It does **not** apply finite-sample adjusted skewness/kurtosis corrections used by some statistical packages. Its p-value is the asymptotic chi-square(2) approximation, not an exact finite-sample probability. Treat it as a descriptive learning diagnostic, especially for small windows; do not use it alone for high-stakes inference.

For a constant window, variance is zero and standardized skewness/kurtosis are undefined, so the API returns `std::nullopt`. Empty, reversed, and data-free windows also return `std::nullopt`. An end position beyond the input naturally uses only indexed observations.

Complexity after the position index exists:
- Project 99/100 moment queries each inspect the bounded 256-value histogram.
- JB combination: O(1).
- Auxiliary storage: O(1) beyond the reused fixed-size histograms.
- Index construction: O(n), performed by the caller.

## API

```cpp
std::optional<ByteWindowJarqueBera> byte_jarque_bera_in_window(
    const BytePositionIndex& index, std::size_t begin, std::size_t end);
```

The result contains observation count, population skewness, Fisher excess kurtosis, JB statistic, and the asymptotic chi-square(2) upper-tail probability.

## Click-by-click run guide

Prerequisites: CMake 3.20+ and a C++20 compiler. Free choices include GCC, Clang, CMake, and Visual Studio Community.

### Linux

1. Install GCC or Clang and CMake with your distribution package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal at the repository root.
4. Configure: `cmake -S "cpp/project 101" -B build/byte-window-jarque-bera -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/byte-window-jarque-bera --parallel`.
6. Test: `ctest --test-dir build/byte-window-jarque-bera --output-on-failure`.
7. Run: `./build/byte-window-jarque-bera/byte_window_jarque_bera_demo`.

### macOS

1. Install Xcode Command Line Tools with `xcode-select --install` and install CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands from Linux.
4. Run the generated demo at `./build/byte-window-jarque-bera/byte_window_jarque_bera_demo`.

### Windows / Visual Studio

1. Install Visual Studio Community with the **Desktop development with C++** workload and CMake support.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 101" -B build/byte-window-jarque-bera -A x64`.
4. Build: `cmake --build build/byte-window-jarque-bera --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-jarque-bera -C Release --output-on-failure`.
6. Run: `build\byte-window-jarque-bera\Release\byte_window_jarque_bera_demo.exe`.

## Regression coverage

The always-active test executable checks:
- Known skewness, excess kurtosis, JB formula, and chi-square(2) tail probability.
- Symmetric samples and kurtosis contribution.
- Subwindow selection.
- Constant, empty, reversed, and data-free windows.
- Unsigned byte extremes 0 and 255.
- End positions beyond input, including a very large end.
- Empty input.

## Verification status

Verified on 2026-12-26 through GitHub Actions ByteWindowJarqueBera CI run #1 (`51864060611`). The Ubuntu hosted job completed successfully: Release configuration, strict-warning compilation, CTest regression suite (1/1), demonstration, and job completion all passed. The test executable contains 21 always-active checks. The demonstration output matched the documented reference values: count=4, skewness=1.154701, excess_kurtosis=-0.666667, Jarque–Bera=0.962963, and asymptotic p-value approximately 0.6179. No separate local build or test execution is claimed.

## Status

Project 101 is complete. Project 102 is the next sequential project and has not started.
