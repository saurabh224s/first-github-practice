# C++ Project 112 — ByteWindowErrorRunDistribution

## Summary

Summarize the distribution of consecutive prediction-error sign runs. Each residual is classified as negative, zero, or positive; adjacent observations with the same sign form one run. The project reports observation and run counts, shortest and longest run, arithmetic mean and median run length, and a frequency histogram indexed by run length.

## Architecture

```text
residual sequence -> sign classification -> run-boundary scan
                   -> run-length collection -> sorted quantiles + frequency histogram
```

- `include/codec/byte_window_error_run_distribution.hpp`: public result type and API.
- `src/byte_window_error_run_distribution.cpp`: sign-run scan and distribution calculations.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_distribution.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, and CTest target.

## Beginner explanation

A residual is `predicted - actual`. Negative means under-prediction, zero means an exact prediction, and positive means over-prediction. A run is a maximal adjacent group with the same sign. For `-2, -1, +3, -5, +5, +5`, the run lengths are `2, 1, 1, 2`. The distribution describes how long same-direction periods tend to persist.

## Intermediate explanation

The scan is linear: start a run at the first residual, extend it while the sign is unchanged, and close it when the sign changes. The histogram stores the number of runs of each length. The mean is observations divided by runs. The median is computed from sorted run lengths; for an even number of runs it is the arithmetic mean of the two middle lengths.

## Advanced notes and complexity

Sign classification uses `(x > 0) - (x < 0)`, avoiding assumptions about residual magnitude. The scan is O(n); sorting run lengths is O(r log r), where r is the number of runs. Auxiliary memory is O(r), and the histogram is O(L), where L is the longest run. Overall time is O(n + r log r). Empty input returns zero-valued metrics and an empty histogram. A zero residual is its own category and therefore splits negative and positive runs. This is descriptive analytics, not a statistical test or causal diagnosis.

## Click-by-click run guide

1. Install a C++20 compiler (GCC, Clang, or MSVC) and CMake 3.20+.
2. Clone the repository and switch to `development/project-series`.
3. Open a terminal in `cpp/project 112`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/byte_window_error_run_distribution_demo`. With a multi-config Windows generator, run `build\Release\byte_window_error_run_distribution_demo.exe`.

## Expected demonstration

```text
observations=9
runs=5
shortest_run=1
longest_run=3
mean_run_length=1.80
median_run_length=2.00
length_1_frequency=2
length_2_frequency=2
length_3_frequency=1
```

## Verification status

Local GNU C++ 14.2.0 Release configure/build completed with strict warnings. CTest passed 1/1 and all 23 always-active assertions passed. The demonstration output matched the values above. Hosted GitHub Actions status is pending and is not claimed as successful.
