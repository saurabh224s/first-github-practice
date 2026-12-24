# C++ Project 75 — ByteDifference

## Summary
ByteDifference computes the sorted multiset difference A - B. Matching occurrences cancel one-for-one: the output contains each byte as many times as its count in A minus its count in B, floored at zero. Both inputs must be sorted and remain unchanged.

Example: A = `01 02 02 03 05 08`, B = `02 04 05 05` produces `01 02 03 08`.

## Architecture and working structure
- `include/codec/byte_difference.hpp`: reusable public API and precondition.
- `src/byte_difference.cpp`: sortedness validation and two-pointer subtraction.
- `src/main.cpp`: deterministic hexadecimal demonstration.
- `tests/test_byte_difference.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone C++20 build and CTest registration.
- `.github/workflows/byte-difference.yml`: hosted Release build and test.

Data flow: validate ordering; compare current values; emit and advance left when left is smaller; advance right when right is smaller; cancel one occurrence from each side on equality; append the remaining left suffix when right is exhausted.

## Beginner-to-advanced explanation
Imagine crossing items off one sorted list using a second list. A smaller left value cannot be canceled by the current or any later right value, so keep it. A smaller right value cannot cancel the current left value, so skip it. Equal values cancel exactly one occurrence. This makes the operation a multiset subtraction rather than ordinary set subtraction.

The implementation uses two forward iterators. Each iterator moves only forward, so the scan is linear. It validates the sorted-input contract with `std::is_sorted`, reserves at most the left input length, and returns a separate vector without modifying either argument. Invalid ordering raises `std::invalid_argument`.

## Complexity
For input lengths n and m, validation and subtraction take O(n + m) time. Output storage is O(n), bounded by the left input. The scan itself uses O(1) auxiliary state.

## Build and run — click-by-click

### Linux / macOS
1. Install GCC 10+ or Clang 12+ and CMake 3.20+.
2. Open a terminal in `cpp/project 75`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/byte_difference_demo`.

### Windows (Visual Studio)
1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 75`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\\Release\\byte_difference_demo.exe`.

Expected demonstration output: `difference=01 02 03 08 `.

## Tests
Thirteen always-active checks cover empty inputs, either side empty, disjoint values, complete cancellation, duplicate-frequency subtraction, right-side excess duplicates, byte boundaries 0/255, partial overlap, repeated values, input immutability, and rejection of unsorted left and right inputs.

## Scope and limitations
This API requires nondecreasing inputs and does not sort them. It performs multiset subtraction (one-for-one cancellation), not set difference and not arithmetic subtraction of byte values. Project 75 is complete following successful hosted verification recorded below. Project 76 has not started.

## Verification record

GitHub Actions ByteDifference run #2 (run ID `51624086440`, head commit `e4e2429ca82a4ae8c24cfba53aa23a5830cec936`) completed successfully on 2026-12-24. The `build-test` job completed with conclusion `success`: Release CMake configuration, strict-warning compilation, CTest regression suite, and demonstration all passed; all substantive workflow steps and job cleanup reported success. The workflow contained no separate local build run, so no local execution is claimed here. Project 75 is complete; Project 76 has not started.
