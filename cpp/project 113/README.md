# C++ Project 113 — ByteWindowErrorRunEntropy

## Summary
Measure how varied the lengths of consecutive prediction-error sign runs are. Each residual is classified as negative, zero, or positive; adjacent equal signs form one maximal run. The project builds a run-length frequency histogram and calculates Shannon entropy in bits plus normalized entropy.

## Architecture and working structure
```
residuals -> classify sign -> scan maximal sign runs -> run-length frequencies
                                                   -> Shannon entropy
                                                   -> normalized entropy
```
- `include/codec/byte_window_error_run_entropy.hpp`: public result structure and API.
- `src/byte_window_error_run_entropy.cpp`: run extraction, histogram and entropy calculation.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_run_entropy.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo and CTest target.

## Beginner explanation
A residual is `predicted - actual`. A negative value means under-prediction, zero means exact prediction, and a positive value means over-prediction. A run is a maximal adjacent group with the same sign. For `-2, -1, +3, -5, +5, +5, +5, 0, 0`, the run lengths are `2, 1, 1, 3, 2`. Their histogram is: length 1 occurs twice, length 2 occurs twice, and length 3 occurs once. Entropy describes how spread out those run-length categories are.

## Intermediate explanation
For each occupied run-length category with frequency `f`, its empirical probability is `p = f / run_count`. Shannon entropy is `H = -sum(p * log2(p))` bits. If all runs have the same length, there is only one occupied category and H is zero. If three run lengths occur equally often, H is `log2(3)`. Normalized entropy divides H by `log2(k)`, where k is the number of occupied run-length categories; this yields a value from zero to one. When k is zero or one, normalized entropy is defined as zero.

## Advanced explanation and complexity
The implementation performs one O(n) scan to identify maximal sign runs, stores r run lengths, and builds a histogram indexed by length. It then visits occupied bins to calculate entropy. Time complexity is O(n + L), where n is the number of residuals and L is the longest run; auxiliary storage is O(r + L). Since L <= n and r <= n, worst-case time and space are O(n). The sign classifier `(x > 0) - (x < 0)` avoids assumptions about residual magnitude. Zero is a distinct class and splits runs. Entropy is descriptive and depends on the chosen run definition and sample; it is not a hypothesis test or causal explanation. Normalization uses occupied categories, not all possible lengths.

## Click-by-click run guide
1. Install a C++20 compiler (GCC, Clang, or MSVC) and CMake 3.20 or newer.
2. Clone the repository and switch to `development/project-series`.
3. Open a terminal in `cpp/project 113`.
4. Configure a Release build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Compile: `cmake --build build --parallel`.
6. Run tests: `ctest --test-dir build --output-on-failure`.
7. Run the demonstration: `./build/byte_window_error_run_entropy_demo`. On Windows with a multi-configuration generator, run `build\Release\byte_window_error_run_entropy_demo.exe`.

## Expected demonstration
```text
observations=9
runs=5
run_length_entropy_bits=1.521928
normalized_entropy=0.960230
length_1_frequency=2
length_2_frequency=2
length_3_frequency=1
```

## Verification record
Local verification on 2026-12-26 used GNU C++ 14.2.0 and CMake Release with `-Wall -Wextra -Wpedantic -Werror`: configuration and compilation succeeded, CTest passed 1/1, all 34 always-active regression assertions passed, and the demonstration output matched the values above. Hosted GitHub Actions run #1 (ID `51974566427`, head commit `6fc32ba8f03a4396b2f6e3a38c5a630b4b8a31fb`) succeeded on 2026-12-26. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all reported success.
