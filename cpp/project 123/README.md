# C++ Project 123 — ByteWindowErrorRunMagnitudeMadScale

## Summary
A dependency-free C++20 tool that groups integer prediction residuals into maximal consecutive negative/zero/positive sign runs, computes each run's mean absolute magnitude, then estimates robust scale using the median absolute deviation (MAD).

## Architecture
1. Scan residuals and split whenever sign category changes.
2. Convert to long double before absolute value, safely handling INT_MIN.
3. Preserve each run's original start, length and mean magnitude.
4. Compute median run magnitude, then median absolute deviation from it.
5. Multiply MAD by 1.482602218505602 for a normal-consistent scale estimate.

## Beginner explanation
A residual is prediction minus observation. Consecutive residuals with the same sign form a run. Each run is summarized by average absolute size. The median is the typical run magnitude; MAD measures the typical distance from that median. MAD is less sensitive than standard deviation to a small number of extreme runs.

## Intermediate and advanced details
For run magnitudes x, raw MAD = median(abs(x - median(x))). The reported normal-consistent scale is 1.482602218505602 × MAD, a calibration factor for normally distributed data. It is a robust scale estimate, not a confidence interval or proof of normality. For fewer than two runs MAD is zero. Even-sized medians use the midpoint of the two central values. Input and original-order run metadata are preserved.

## Complexity
For n residuals and r runs, extraction is O(n), sorting is O(r log r), and additional storage is O(r). Total O(n + r log r).

## Build and run — click-by-click
Prerequisites: C++20 compiler (GCC 10+, Clang 12+, recent MSVC) and CMake 3.20+. No external libraries.

### Linux / macOS
1. Open Terminal and change directory to cpp/project 123.
2. Run cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
3. Run cmake --build build --parallel.
4. Run ctest --test-dir build --output-on-failure.
5. Run ./build/byte_window_error_run_magnitude_mad_scale_demo.

### Windows
1. Install Visual Studio Build Tools with Desktop development with C++ and CMake.
2. Open Developer PowerShell and change directory to cpp/project 123.
3. Run cmake -S . -B build.
4. Run cmake --build build --config Release.
5. Run ctest --test-dir build -C Release --output-on-failure.
6. Run ./build/Release/byte_window_error_run_magnitude_mad_scale_demo.exe.

## Regression coverage
23 dependency-free checks cover run boundaries/means, odd/even medians, raw/scaled MAD, zero MAD, all-zero and empty input, single input, alternating signs, zero boundaries, and INT_MIN/INT_MAX.
