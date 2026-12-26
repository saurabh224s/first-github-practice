# C++ Project 111 — ByteWindowErrorRunStats

## Summary
Measure persistence and magnitude in a byte-prediction error stream. For each paired observation, residual = predicted - actual and its sign is negative, zero, or positive. Consecutive equal signs form a run. This project reports the total run count, number of runs by sign, longest run, mean run length, and maximum absolute residual.

Example: actual `20 20 20 20 20 20 20 20`, predicted `18 19 23 15 25 25 25 50` produces signs `- - + - + + + +`, four runs, two negative runs, two positive runs, longest run four, mean run length 2.00, and maximum absolute residual 30.

## Architecture / working structure
```text
paired uint8 spans -> validate -> promote and subtract -> classify sign
 -> one-pass run-boundary scan -> update sign counts/longest run/max magnitude
 -> derive mean run length -> statistics result
```
- `include/codec/byte_window_error_run_stats.hpp`: public result type and API.
- `src/byte_window_error_run_stats.cpp`: validation and single-pass statistics.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_stats.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, and CTest registration.

## Beginner explanation
A residual is predicted minus actual. A negative residual means under-prediction, a positive residual means over-prediction, and zero means an exact prediction. A run is a consecutive stretch with the same sign. Long runs can reveal persistent direction bias; the maximum absolute residual captures the largest miss regardless of direction.

## Intermediate explanation
Let `s[i]` be the sign of residual `e[i]`. A run begins at index zero or whenever `s[i] != s[i-1]`. If there are `R` runs over `n` observations, mean run length is `n/R`. Counts by sign count runs, not observations. `longest_run` is the maximum number of consecutive observations in one run.

## Advanced explanation
- Each `uint8_t` operand is promoted to `int` before subtraction, so residuals safely lie in [-255, 255].
- One left-to-right scan detects boundaries and updates all counters; time O(n), auxiliary storage O(1).
- Empty and unequal-sized spans are rejected with `std::nullopt`; one observation is valid.
- Mean run length is represented as `double`.
- Sign runs discard magnitude sequence detail. `max_absolute_residual` preserves one magnitude diagnostic, not the full residual series.

## Click-by-click build and run
Prerequisites: CMake 3.20+ and a C++20 compiler. GCC, Clang, and Visual Studio Community are free options.
1. Clone the repository and switch to branch `development/project-series`.
2. Open a terminal at the repository root.
3. Configure: `cmake -S "cpp/project 111" -B build/byte-window-error-run-stats -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/byte-window-error-run-stats --parallel`.
5. Test: `ctest --test-dir build/byte-window-error-run-stats --output-on-failure`.
6. Run: `./build/byte-window-error-run-stats/byte_window_error_run_stats_demo`.

Windows PowerShell / Visual Studio:
1. Configure with the same command (omit `-DCMAKE_BUILD_TYPE=Release` for a multi-configuration generator).
2. Build: `cmake --build build/byte-window-error-run-stats --config Release --parallel`.
3. Test: `ctest --test-dir build/byte-window-error-run-stats -C Release --output-on-failure`.
4. Run: `build/byte-window-error-run-stats/Release/byte_window_error_run_stats_demo.exe`.

## Expected output
```text
observations=8
runs=4
negative_runs=2
zero_runs=0
positive_runs=2
longest_run=4
mean_run_length=2.00
max_absolute_residual=30
```
