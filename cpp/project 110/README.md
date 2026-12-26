# C++ Project 110 — ByteWindowErrorRuns

## Summary
Run-length encode the direction of prediction residuals. For each pair, residual = predicted - actual; signs are negative, zero, or positive. Adjacent observations with the same sign form one run. Each run retains its sign, zero-based start index, length, first residual, and last residual.

Example: actual `10 20 30 40 50 60`, predicted `8 19 33 35 55 65` gives residuals `-2 -1 +3 -5 +5 +5` and four sign runs: negative (2), positive (1), negative (1), positive (2).

## Architecture / working structure
```text
paired byte spans -> validate -> signed residual vector -> classify signs
 -> scan in input order -> extend current run or start a new run -> result
```
- `include/codec/byte_window_error_runs.hpp`: public types and API.
- `src/byte_window_error_runs.cpp`: residual calculation and one-pass run construction.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_window_error_runs.cpp`: always-active regression assertions.
- `CMakeLists.txt`: C++20 library, demo, and CTest registration.

## Beginner explanation
A prediction residual is predicted minus actual. Negative means under-prediction; positive means over-prediction; zero means exact. A sign run groups consecutive observations sharing the same direction, making persistent bias and direction changes easier to see than a raw list of errors.

## Intermediate explanation
For residual sequence e[0..n), define sign(e) as negative, zero, or positive. A run is a maximal half-open interval [begin, begin + length) whose residuals all have the same sign. Runs partition the original observations: the first begins at zero, each next run begins where the previous ends, and run lengths sum to n.

## Advanced notes
- Promote each uint8_t to int before subtraction; residuals lie in [-255, 255].
- The scan is O(n) time. The result retains n residuals and at most n runs, so O(n) storage.
- Empty and unequal-length inputs return nullopt; one observation is valid and yields one run.
- This is run-length encoding of signs, not exact residuals. First/last residuals are retained for context; intermediate magnitudes remain in the residual vector.

## Click-by-click build and run
Prerequisites: CMake 3.20+ and a C++20 compiler (GCC, Clang, or Visual Studio Community are free).
1. Clone the repository and check out `development/project-series`.
2. Open a terminal at the repository root.
3. Configure: `cmake -S "cpp/project 110" -B build/byte-window-error-runs -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/byte-window-error-runs --parallel`.
5. Test: `ctest --test-dir build/byte-window-error-runs --output-on-failure`.
6. Run: `./build/byte-window-error-runs/byte_window_error_runs_demo`.
Windows: build with `cmake --build build/byte-window-error-runs --config Release`, test with `ctest --test-dir build/byte-window-error-runs -C Release --output-on-failure`, and run `build\\byte-window-error-runs\\Release\\byte_window_error_runs_demo.exe`.

## Expected output
```text
observations=6
runs=4
negative begin=0 length=2 first=-2 last=-1
positive begin=2 length=1 first=3 last=3
negative begin=3 length=1 first=-5 last=-5
positive begin=4 length=2 first=5 last=5
```
