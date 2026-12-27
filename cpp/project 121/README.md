# C++ Project 121 — ByteWindowErrorRunMagnitudeHuberMean

## Summary
This C++20 command-line project groups integer prediction residuals into maximal consecutive runs having the same sign (negative, zero, or positive). It computes each run's mean absolute magnitude, then estimates a robust central magnitude with the Huber M-estimator. Unlike a plain mean, the Huber score limits the influence of observations farther than delta from the estimate.

## Architecture
1. **Input:** accepts std::span<const int> and a positive finite delta.
2. **Run extraction:** one pass splits whenever residual sign changes; conversion to long double before absolute value safely handles INT_MIN.
3. **Descriptive statistic:** calculates the arithmetic mean of run means for comparison.
4. **Robust estimator:** solves sum(clamp(x_i - mu, -delta, delta)) = 0 by deterministic bisection over the minimum-to-maximum run-magnitude interval.
5. **Presentation:** demo prints counts, delta, arithmetic mean, Huber estimate and iteration count.

## Beginner explanation
A residual is the difference between a prediction and its observed value. Consecutive residuals with the same sign form a run. For each run, this program averages the absolute residual sizes. An ordinary average can be pulled toward a very large run. The Huber estimator reduces that pull: values close to the estimate contribute their full difference, while farther values contribute only delta in either direction.

## Intermediate and advanced details
The location estimate is the root of the monotone Huber score. Bisection provides deterministic convergence without relying on an unconstrained Newton step. The estimate lies between the smallest and largest run means. A large delta approaches the arithmetic mean; a small delta behaves more like a robust median. Delta uses the same units as run magnitudes and must be finite and greater than zero. This estimates location, not scale; choosing delta requires domain knowledge.

## Complexity
For n residual observations and r sign runs, extraction takes O(n) time and O(r) storage. Each score evaluation costs O(r); at most 128 bisection iterations are performed. Total time is O(n + 128r), additional storage O(r).

## Build and run — click-by-click
### Prerequisites
Install a C++20 compiler (GCC 10+, Clang 12+, or recent MSVC) and CMake 3.20+. No external libraries are required.
### Linux
1. Open Terminal.
2. Change directory to cpp/project 121.
3. Run cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
4. Run cmake --build build --parallel.
5. Run ctest --test-dir build --output-on-failure.
6. Run ./build/byte_window_error_run_magnitude_huber_mean_demo.
### macOS
1. Open Terminal and install Xcode Command Line Tools (xcode-select --install) if needed.
2. Change directory to cpp/project 121.
3. Run the same CMake configure, build, and CTest commands shown for Linux.
4. Run ./build/byte_window_error_run_magnitude_huber_mean_demo.
### Windows
1. Install Visual Studio Build Tools with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell.
3. Change directory to cpp/project 121.
4. Run cmake -S . -B build.
5. Run cmake --build build --config Release.
6. Run ctest --test-dir build -C Release --output-on-failure.
7. Run ./build/Release/byte_window_error_run_magnitude_huber_mean_demo.exe.

## Regression coverage
The dependency-free test executable uses always-active checks for run boundaries and means, robust-vs-arithmetic behavior, constant and zero data, single/empty input, INT_MIN, bounded iterations, large-delta behavior, and invalid zero/negative/NaN delta values.
