# C++ Project 83 — ByteUpperBound

## Summary
ByteUpperBound finds the first index in a sorted byte sequence whose value is **strictly greater** than a target. This is the upper-bound insertion position: inserting the target there places it after all existing equal values while preserving nondecreasing order.

```text
Values:  01 02 02 05 08 0D 15
Target:  02
Index:   4
```

The project is a dependency-free C++20 library with a demonstration executable and always-active regression tests.

## Architecture and working structure
- `include/codec/byte_upper_bound.hpp`: public span-based API and contract.
- `src/byte_upper_bound.cpp`: sortedness validation and `std::upper_bound` implementation.
- `src/main.cpp`: runnable demonstration.
- `tests/test_byte_upper_bound.cpp`: 19 regression checks.
- `CMakeLists.txt`: library, demo, and CTest targets.
- `.github/workflows/byte-upper-bound.yml`: hosted Release build/test workflow.

## Beginner-to-advanced explanation
A lower bound points to the first element that is greater than or equal to a target. An upper bound points to the first element that is **greater** than the target. The difference matters when duplicates exist: for `{1, 2, 2, 2, 5}`, the upper bound of `2` is index 4, after the entire run of twos.

The implementation uses `std::upper_bound`, a standard binary-search algorithm over a sorted range. It maintains a candidate interval and repeatedly discards half: values less than or equal to the target are skipped to the right, while a value greater than the target keeps the left side as a possible answer. The returned iterator is converted to a zero-based index. If no value is greater, the result is `values.size()`.

The API validates the sorted precondition with `std::is_sorted` and throws `std::invalid_argument` for unsorted data. This validation costs O(n); the upper-bound search itself is O(log n), so the complete checked operation is O(n) time and O(1) auxiliary space. Inputs are accepted as `std::span<const std::uint8_t>`, allowing vectors and arrays without copying or mutation.

## API
```cpp
std::size_t byte_upper_bound::find(
    std::span<const std::uint8_t> values,
    std::uint8_t target);
```
The result is always in `[0, values.size()]`. For duplicate values it points after the final equal value. An index equal to the sequence length means every element is less than or equal to the target.

## Click-by-click run guide
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and checkout `development/project-series`.
3. Open a terminal or PowerShell at the repository root.
4. Configure: `cmake -S "cpp/project 83" -B "cpp/project 83/build" -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build "cpp/project 83/build" --parallel`.
6. Test: `ctest --test-dir "cpp/project 83/build" --output-on-failure`.
7. Run Linux/macOS: `"cpp/project 83/build/byte_upper_bound_demo"`.
8. Run Windows: `cpp/project 83/build/Release/byte_upper_bound_demo.exe`.

On Ubuntu/Debian install `g++ cmake git` through apt. On macOS install Xcode Command Line Tools. On Windows install Visual Studio Community with **Desktop development with C++** and CMake.

## Regression coverage
The 19 checks cover empty input; singleton values below/equal/above the target; targets below minimum and at/above maximum; first, interior, and end positions; duplicate runs and all-equal data; byte boundaries 0 and 255; gaps; unsorted and descending input rejection; input immutability; and compatibility with `std::array` through `std::span`. Checks remain active in Release builds.

## Verification record

Local verification with GNU C++ 14.2.0 and CMake Release mode: configuration and strict-warning compilation succeeded; CTest passed 1/1; the regression executable reported `19 checks passed`; the demonstration printed `upper_bound_index=3`.

Hosted verification: GitHub Actions ByteUpperBound run #2 (run ID `51730979577`, head commit `6ad676542c59944d8a6f20a288b7cdf68459b617`) completed successfully on 2026-12-25. The `build-test` job concluded `success`; checkout, Release configuration, strict-warning compilation, regression tests, demonstration, and job completion all succeeded. The run was triggered after the MSVC warning-portability update. Project 83 is complete; Project 84 has not started.
