# C++ Project 82 — ByteLowerBound

## Summary
ByteLowerBound finds the insertion position of a target byte in a sorted byte sequence. The returned index is the first position whose value is greater than or equal to the target; if every value is smaller, it returns the sequence length. It is a small, reusable C++20 library with a demonstration and dependency-free regression tests.

## Architecture and working structure
- `include/codec/byte_lower_bound.hpp`: public span-based API and contract.
- `src/byte_lower_bound.cpp`: sorted-input validation and lower-bound search.
- `src/main.cpp`: runnable example.
- `tests/test_byte_lower_bound.cpp`: 17 always-active regression checks.
- `CMakeLists.txt`: library, demo, and CTest target.
- `.github/workflows/byte-lower-bound.yml`: hosted Release build and test workflow.

## Beginner-to-advanced explanation
Imagine inserting a value into a sorted row while keeping the row sorted. The correct insertion point is before the first element that is not smaller than the target. That is exactly the lower-bound operation.

Binary search keeps a half-open search interval `[first, last)`. At each step it examines the midpoint. If the midpoint value is smaller than the target, the answer must be to its right; otherwise the midpoint may itself be the answer, so the upper end moves left. When the interval becomes empty, `first` is the insertion position. `std::lower_bound` implements this well-known algorithm.

The API first checks `std::is_sorted`, and throws `std::invalid_argument` for unsorted input instead of returning a misleading position. It accepts `std::span<const std::uint8_t>` to view arrays and vectors without copying. Validation costs O(n), binary search costs O(log n), so the complete checked call is O(n) time and O(1) auxiliary space. If the caller already guarantees sorted input, the lower-bound search itself is O(log n).

## API
```cpp
std::size_t byte_lower_bound::find(
    std::span<const std::uint8_t> values,
    std::uint8_t target);
```
The result is in `[0, values.size()]`. A result equal to `values.size()` means the target is greater than every element. For duplicate values, the first matching index is returned.

## Example
For `{1, 2, 2, 5, 8, 13, 21}` and target `4`, the result is `3`: inserting `4` at index 3 preserves sorted order.

## Click-by-click run guide
1. Install a C++20 compiler, CMake 3.20 or newer, and Git.
2. Clone the repository and checkout `development/project-series`.
3. Open a terminal in the repository root.
4. Configure: `cmake -S "cpp/project 82" -B "cpp/project 82/build" -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build "cpp/project 82/build" --parallel`.
6. Test: `ctest --test-dir "cpp/project 82/build" --output-on-failure`.
7. Run on Linux/macOS: `"cpp/project 82/build/byte_lower_bound_demo"`.
8. Run on Windows: `cpp/project 82/build/Release/byte_lower_bound_demo.exe`.

On Ubuntu/Debian, install `g++ cmake git` through apt. On macOS, install Xcode Command Line Tools. On Windows, install Visual Studio Community with **Desktop development with C++**, plus CMake; the commands work from a Developer PowerShell or terminal with CMake on PATH.

## Regression coverage
The 17 checks cover empty input; singleton values below, equal to, and above the target; first/last positions; duplicate-first semantics; interior hits and gaps; below-minimum and above-maximum insertion points; all-zero and all-255 sequences; and rejection of unsorted and descending inputs. The checks remain active in Release builds.

## Verification status
Local verification was performed with GNU C++ 14.2.0 and CMake Release mode. Configuration and strict-warning compilation (`-Wall -Wextra -Wpedantic -Werror`) succeeded; CTest passed 1/1; the regression executable reported `17 checks passed`; the demonstration printed `lower_bound_index=3`. Hosted GitHub Actions ByteLowerBound run #1 (ID `51716791521`, source commit `c01031887805b9ab13a772b83e4e5b40860deade`) completed successfully on 2026-12-25. Release configuration, strict-warning build, CTest regression suite, demonstration, and job completion all passed. Project 82 is complete; Project 83 has not started.
