# C++ Project 81 — ByteMembership

## Summary
ByteMembership answers whether a byte occurs in a sorted byte sequence. It exposes a reusable C++20 API, a small demonstration, and dependency-free regression tests. Duplicate values are supported; membership is true if at least one occurrence matches.

## Architecture and working structure
- `include/codec/byte_membership.hpp`: public span-based API.
- `src/byte_membership.cpp`: sortedness validation and binary search.
- `src/main.cpp`: runnable example.
- `tests/test_byte_membership.cpp`: 16 always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, and CTest target.
- `.github/workflows/byte-membership.yml`: hosted build/test workflow.

## Beginner-to-advanced explanation
A sorted sequence places smaller bytes before larger bytes. Binary search checks the middle element: if it equals the target, the answer is true; if it is smaller, only the right half can contain the target; if it is larger, only the left half can. Each comparison approximately halves the remaining search interval. `std::binary_search` implements this established algorithm.

The API first validates the precondition with `std::is_sorted`; unsorted input throws `std::invalid_argument` rather than silently returning a potentially incorrect result. It accepts `std::span<const std::uint8_t>` so arrays and vectors can be viewed without copying. Search is O(log n), validation is O(n), and the complete checked call is therefore O(n) time with O(1) auxiliary space. If callers can guarantee sorted input and validation is removed in a future explicitly named unchecked API, the search portion is O(log n).

## API
```cpp
bool byte_membership::contains_sorted(
    std::span<const std::uint8_t> values, std::uint8_t value);
```

## Click-by-click run guide
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and checkout `development/project-series`.
3. Open a terminal in the repository root.
4. Configure: `cmake -S "cpp/project 81" -B "cpp/project 81/build" -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build "cpp/project 81/build" --parallel`.
6. Test: `ctest --test-dir "cpp/project 81/build" --output-on-failure`.
7. Run Linux/macOS: `"cpp/project 81/build/byte_membership_demo"`.
8. Run Windows: `cpp/project 81/build/Release/byte_membership_demo.exe`.

Windows users can install Visual Studio Community with **Desktop development with C++**. macOS users can install Xcode Command Line Tools. On Ubuntu/Debian, install `g++ cmake git` using the package manager.

## Regression coverage
The suite checks empty and singleton inputs, hits and misses, duplicate values, first/last/interior positions, byte boundaries 0 and 255, gaps, and unsorted-input rejection. Checks remain active in Release builds.

## Verification status
Implementation and documentation are in progress. Verification results will be recorded only after the exact committed snapshot is built and its tests are executed.
