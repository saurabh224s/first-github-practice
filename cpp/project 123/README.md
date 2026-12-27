# C++ Project 123 — ByteWindowErrorRunMagnitudeQnScale

## Summary
A dependency-free C++20 implementation of the Qn robust scale estimator over mean absolute magnitudes of maximal consecutive residual-sign runs. Unlike Project 122's MAD estimator, Qn is based on pairwise absolute differences and a specified order statistic.

## Architecture
1. Split residuals into maximal negative/zero/positive sign runs.
2. Convert to long double before absolute value, safely handling INT_MIN.
3. Compute each run's mean absolute magnitude.
4. Form all pairwise absolute differences between run magnitudes.
5. Select the k-th smallest distance, where h=floor(r/2)+1 and k=h(h-1)/2 (one-based).
6. Multiply by 2.2219, the asymptotic Gaussian consistency factor.

## Beginner explanation
MAD measures distances from a median. Qn instead measures distances between pairs of observations, so it does not need a separately estimated center. The selected low order statistic makes it resistant to a minority of extreme run magnitudes. With fewer than two runs there are no pairs and the estimate is zero.

## Advanced details and limitations
For r run magnitudes x, form d(i,j)=|x[i]-x[j]| for i<j. The raw Qn is the k-th smallest distance using the one-based rank above. The returned scale is 2.2219*raw_qn. This educational implementation uses the asymptotic consistency factor and deliberately omits finite-sample correction. It is a scale estimate, not a confidence interval or a normality test. Run metadata, pair count, selected rank, raw Qn, and scaled estimate are returned.

## Complexity
For n residuals and r runs, extraction is O(n); pair construction is O(r^2); sorting is O(r^2 log r) time and O(r^2) memory. This clear reference implementation targets moderate run counts; large-data production implementations should use selection algorithms or specialized Qn methods.

## Click-by-click build and run
Prerequisites: C++20 compiler (GCC 10+, Clang 12+, recent MSVC) and CMake 3.20+. No third-party packages.

### Linux/macOS
1. Open Terminal and change directory to `cpp/project 123`.
2. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. Run `cmake --build build --parallel`.
4. Run `ctest --test-dir build --output-on-failure`.
5. Run `./build/byte_window_error_run_magnitude_qn_scale_demo`.

### Windows
1. Install Visual Studio Build Tools with Desktop development with C++ and CMake.
2. Open Developer PowerShell and change directory to `cpp/project 123`.
3. Run `cmake -S . -B build`.
4. Run `cmake --build build --config Release`.
5. Run `ctest --test-dir build -C Release --output-on-failure`.
6. Run `./build/Release/byte_window_error_run_magnitude_qn_scale_demo.exe`.

Regression coverage includes run boundaries and means, pairwise count/rank, known Qn values, two-run input, zero dispersion, empty/single/zero input, and INT_MIN/INT_MAX.

CI note: the workflow executes from this directory to avoid shell-path quoting ambiguity.
