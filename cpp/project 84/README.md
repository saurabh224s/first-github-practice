# C++ Project 84 — ByteEqualRange

## Summary

ByteEqualRange finds the complete half-open index interval containing every occurrence of a target byte in a sorted byte sequence. It returns `[first, last)`: `first` is the first matching index and `last` is one past the final matching index. If the target is absent, both indices identify its sorted insertion position.

Example:

```text
Values:  01 02 02 02 05 08
Target:  02
Range:   [1, 4)
Count:   3
```

The project is a dependency-free C++20 library with a demonstration executable, CMake build, and always-active regression checks.

## Architecture and working structure

- `include/codec/byte_equal_range.hpp`: public `Range` value type and span-based API.
- `src/byte_equal_range.cpp`: sorted-input validation, then `std::lower_bound` and `std::upper_bound`.
- `src/main.cpp`: small runnable demonstration.
- `tests/test_byte_equal_range.cpp`: regression coverage for empty/missing/present values, duplicates, boundaries, unsorted rejection, immutability, and `std::array`.
- `CMakeLists.txt`: library, demo, test executable, and CTest registration.
- `.github/workflows/byte-equal-range.yml`: hosted Release build and test workflow.

### Data flow

```text
sorted byte span
    |
    v
validate nondecreasing order -- invalid --> invalid_argument
    |
    v
lower_bound(target) -> first matching position
    |
    v
upper_bound(target) -> one-past-last matching position
    |
    v
Range{first, last}; count = last - first
```

## Beginner-to-advanced explanation

### 1. Understand the result

A normal membership check answers only whether a value exists. An equal range answers where all copies of that value live. The half-open convention includes `first` and excludes `last`, matching standard C++ iterator ranges.

For `{1, 2, 2, 2, 5}`, the equal range for `2` is `[1, 4)`. Its size is `4 - 1 = 3`.

### 2. Why two binary searches?

- `std::lower_bound` finds the first element that is not less than the target.
- `std::upper_bound` finds the first element that is greater than the target.

Together they bracket the entire duplicate run. When no value matches, the two iterators are equal and describe the insertion point.

### 3. Input contract

The sequence must already be sorted in nondecreasing order. The API checks this with `std::is_sorted` and throws `std::invalid_argument` if the precondition is violated. The input is exposed as `std::span<const std::uint8_t>`, so vectors and arrays can be viewed without copying or mutation.

### 4. Complexity

The explicit sortedness validation costs O(n). Each binary search costs O(log n), so the complete checked API costs O(n) time and O(1) auxiliary space. If a caller can guarantee sorted input externally, the two bound searches themselves are O(log n).

### 5. API

```cpp
namespace byte_equal_range {
struct Range {
    std::size_t first;
    std::size_t last;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
};

Range find(std::span<const std::uint8_t> values,
           std::uint8_t target);
}
```

The returned indices always satisfy `0 <= first <= last <= values.size()`.

## Click-by-click run guide

### Prerequisites

Install a C++20 compiler, CMake 3.20 or newer, and Git. All tools are free/open-source except the optional Microsoft compiler distribution.

### 1. Get the repository

```bash
git clone https://github.com/saurabh224s/first-github-practice.git
cd first-github-practice
git switch development/project-series
```

### 2. Configure

From the repository root:

```bash
cmake -S "cpp/project 84" -B "cpp/project 84/build" -DCMAKE_BUILD_TYPE=Release
```

### 3. Build

```bash
cmake --build "cpp/project 84/build" --parallel
```

### 4. Run tests

```bash
ctest --test-dir "cpp/project 84/build" --output-on-failure
```

### 5. Run the demonstration

Linux/macOS:

```bash
"cpp/project 84/build/byte_equal_range_demo"
```

Windows PowerShell with a multi-configuration generator:

```powershell
& "cpp/project 84/build/Release/byte_equal_range_demo.exe"
```

Expected output:

```text
equal_range=[1, 4) count=3
```

### Platform setup notes

- Ubuntu/Debian: install `g++ cmake git` with the system package manager.
- macOS: install Xcode Command Line Tools and CMake.
- Windows: install Visual Studio Community with **Desktop development with C++** and CMake, or use an installed LLVM/MinGW toolchain.

## Regression coverage

The suite checks empty input, targets below/inside/above the range, singleton input, first/interior/final positions, duplicate runs, all-equal input, bytes 0 and 255, missing targets, unsorted and descending input rejection, input immutability, and `std::array` compatibility. Its CHECK macro remains active in Release builds.

## Verification record

The fetched project source and test snapshot was independently reconstructed in a temporary local build directory and verified with GNU C++ 14.2.0 and CMake 3.31.6 in Release mode. Configuration and strict-warning compilation with `-Wall -Wextra -Wpedantic -Werror` succeeded; CTest passed 1/1; the regression executable reported `20 checks passed`; and the demonstration printed `equal_range=[1, 4) count=3`.

Hosted verification: GitHub Actions ByteEqualRange run #2 (run ID `51738281233`) completed successfully on 2026-12-25. The `build-test` job concluded `success`; checkout, Release configuration, strict-warning compilation, regression tests, demonstration, and job completion all succeeded. Project 84 is complete; Project 85 has not started.
