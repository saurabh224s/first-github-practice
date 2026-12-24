# C++ Project 66 — BytePercentile

## Summary
BytePercentile selects a percentile from unsigned-byte observations using the **nearest-rank** definition. For n values and percentile p in [1,100], the one-based rank is ceil(p*n/100). Empty input returns std::nullopt; invalid p throws std::invalid_argument. Caller input is preserved.

## Architecture and working structure
The API validates p, computes the rank with integer arithmetic, copies the input, then uses std::nth_element to place the requested order statistic at its selected index. Demo and tests call the same public library.

```text
cpp/project 66/
├── CMakeLists.txt
├── README.md
├── include/stats/byte_percentile.hpp
├── src/byte_percentile.cpp
├── src/main.cpp
└── tests/test_byte_percentile.cpp
```

## Beginner-to-advanced explanation
A percentile answers what value occupies a percentage position after ordering data. This project explicitly uses nearest-rank, not interpolation: calculate ceil(p*n/100), then convert the one-based rank to a zero-based index. With ten sorted observations, P90 is rank nine. std::nth_element guarantees the selected element matches a fully sorted sequence without sorting all elements. A private copy preserves the caller's input. Integer arithmetic avoids floating-point rank-rounding issues.

## Complexity
Expected selection time O(n); the input-preserving copy uses O(n) additional storage. The remaining elements are not stably ordered.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20+.
2. Open a terminal in `cpp/project 66`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run `./build/byte_percentile_demo` (Windows: `build\Release\byte_percentile_demo.exe`).

Expected demo: `p90=90`.

## Scope and limitations
Input is limited to bytes (0–255), p is an integer from 1 through 100, and the estimator is nearest-rank. This is not an interpolated quantile estimator and does not support streaming input.

## Local verification
GNU C++ 14.2.0, CMake Release, strict warnings (-Wall -Wextra -Wpedantic -Werror): build succeeded, CTest 1/1 passed, the regression executable reported 11 checks passed, and the demo printed p90=90 on 2026-12-24. Hosted CI is pending.


## Hosted CI verification

GitHub Actions run #1 (`51516802732`) completed successfully on 2026-12-24. The `build-test` job completed with conclusion `success`; all eight job steps passed, including Release CMake configuration, strict-warning compilation, regression tests, demonstration, and job cleanup. See [the workflow run](https://github.com/saurabh224s/first-github-practice/actions/runs/51516802732).