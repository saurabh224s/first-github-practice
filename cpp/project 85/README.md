# C++ Project 85 — ByteBinarySearch

## Summary

ByteBinarySearch finds the **first occurrence** of a target byte in a sorted byte sequence. It returns an optional zero-based index: a value means the byte was found; an empty optional means it was absent. Duplicate values are handled deliberately: the first matching position is returned.

Example:

```text
Values:  01 02 02 02 05 08
Target:  02
Result:  found=true index=1

Target:  04
Result:  found=false
```

The project is a dependency-free C++20 library, demonstration executable, CMake build, and always-active regression suite.

## Architecture and working structure

- `include/codec/byte_binary_search.hpp`: public span-based API returning `std::optional<std::size_t>`.
- `src/byte_binary_search.cpp`: sorted-input validation and first-match search using `std::lower_bound`.
- `src/main.cpp`: small runnable demonstration.
- `tests/test_byte_binary_search.cpp`: boundary, duplicate, absent-value, invalid-order, immutability, and array-compatibility checks.
- `CMakeLists.txt`: library, demo, test executable, and CTest registration.
- `.github/workflows/byte-binary-search.yml`: hosted Release build and test workflow.

### Data flow

```text
const byte span
     |
     v
validate nondecreasing order -- invalid --> invalid_argument
     |
     v
std::lower_bound(target)
     |
     v
iterator == end OR *iterator != target?
     | yes                         | no
     v                             v
std::nullopt                iterator - begin
                                   |
                                   v
                             first index
```

## Beginner-to-advanced explanation

### 1. What problem does it solve?

A linear search checks values one at a time. Binary search repeatedly halves a sorted search interval, so it can locate a value with logarithmically many comparisons. This project answers a precise question: where is the first copy of the target?

### 2. Why lower_bound?

`std::lower_bound` returns the first iterator whose value is not less than the target. If that iterator is at the end, the target is absent. Otherwise, one equality check distinguishes an exact match from the next larger value. This naturally handles duplicates without an extra scan.

### 3. Why optional?

Index zero is a valid answer, so it cannot also represent "not found." `std::optional<std::size_t>` makes absence explicit and prevents sentinel-index ambiguity. Callers can test the optional before dereferencing it.

### 4. Input contract and safety

The input must be sorted in nondecreasing order. The function checks this using `std::is_sorted` and throws `std::invalid_argument` when the precondition is violated. A `std::span<const std::uint8_t>` accepts vectors and arrays without copying and prevents mutation through the API.

### 5. Complexity

The explicit sortedness check takes O(n). The lower-bound search itself takes O(log n) comparisons. Therefore the complete defensive API takes O(n) time and O(1) auxiliary space. If the caller already guarantees sorted input and validation is removed in a separately designed unchecked API, the search portion remains O(log n).

### 6. Public API

```cpp
namespace byte_binary_search {
std::optional<std::size_t> find_first(
    std::span<const std::uint8_t> values,
    std::uint8_t target);
}
```

The returned index, when present, is the smallest index `i` for which `values[i] == target`.

## Click-by-click run guide

### Prerequisites

Install a C++20 compiler, CMake 3.20 or newer, and Git. These tools are free/open-source except the optional Microsoft compiler distribution.

### 1. Clone and select the development branch

```bash
git clone https://github.com/saurabh224s/first-github-practice.git
cd first-github-practice
git switch development/project-series
```

### 2. Configure from the repository root

```bash
cmake -S "cpp/project 85" -B "cpp/project 85/build" -DCMAKE_BUILD_TYPE=Release
```

### 3. Build

```bash
cmake --build "cpp/project 85/build" --parallel
```

### 4. Run regression tests

```bash
ctest --test-dir "cpp/project 85/build" --output-on-failure
```

### 5. Run the demonstration

Linux/macOS:

```bash
"cpp/project 85/build/byte_binary_search_demo"
```

Windows PowerShell with a multi-configuration generator:

```powershell
& "cpp/project 85/build/Release/byte_binary_search_demo.exe"
```

Expected output:

```text
found=true index=1
```

### Platform setup notes

- Ubuntu/Debian: install `g++ cmake git` using the system package manager.
- macOS: install Xcode Command Line Tools and CMake.
- Windows: install Visual Studio Community with **Desktop development with C++** and CMake, or use an installed LLVM/MinGW toolchain.

## Regression coverage

The always-active CHECK suite covers empty input, singleton hit/miss, first/middle/last positions, targets below and above the range, duplicate first-occurrence behavior, all-equal values, byte values 0 and 255, absent interior values, unsorted/descending rejection, input immutability, and `std::array` compatibility. Checks remain enabled in Release builds.

## Verification record

Local verification was run against the project source snapshot using GNU C++ 14.2.0 and CMake Release mode with `-Wall -Wextra -Wpedantic -Werror`. Configuration and compilation succeeded; CTest passed 1/1; the regression executable reported 19 checks passed; and the demo printed `found=true index=1`.

Hosted verification: GitHub Actions ByteBinarySearch run #1 (run ID `51746738300`, head commit `9a00995acddd14bf11e0e2aaed03a96c3787fa7e`) completed successfully on 2026-12-25. Release configuration, strict-warning compilation, regression tests, demonstration, and job completion all succeeded. Project 85 is complete; Project 86 is next and has not started.
