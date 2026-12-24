# C++ Project 65 — ByteMedian

## Summary
ByteMedian computes the statistical median of an unsigned-byte collection. Odd-sized inputs return the middle value; even-sized inputs return the arithmetic mean of the two middle values. Empty input returns `std::nullopt`.

## Architecture and working structure
The API copies the vector, uses `std::nth_element` to place the upper middle value, then obtains the largest value in the lower partition for even-sized inputs. It does not fully sort the collection and never mutates caller data.

## Beginner-to-advanced explanation
The median is the central value after ordering data. For an odd number of elements there is one central item. For an even number there are two central items, and this project defines the median as their arithmetic average (which may be fractional, such as 127.5). Selection with `nth_element` finds the upper middle in average linear time; `max_element` finds the lower middle in the left partition. Converting both bytes to double before adding avoids narrow integer arithmetic.

## Complexity
Expected time O(n); additional storage O(n) for the input-preserving copy. No full sort is required. Empty input has no median.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20+.
2. Open a terminal in `cpp/project 65`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run: `./build/byte_median_demo` (Windows: `build\Release\byte_median_demo.exe`).

## Expected demonstration
```text
median=7.0
```

## Verification
Project is active. Source, ten regression checks, CMake, demo, architecture, learning explanation, and run guide are committed. Local and hosted verification are pending.

## Local verification record

Verified locally on 2026-12-24 using GNU C++ 14.2.0 and CMake Release with `-Wall -Wextra -Wpedantic -Werror`. CMake configure and build succeeded, CTest reported 1/1 test passed, the regression executable reported **10 checks passed**, and the demo printed `median=7.0`. Hosted GitHub Actions verification is pending.

## Hosted CI verification

GitHub Actions ByteMedian run #1 (run ID `51508605309`, commit `42059096f4affd338ff4be02e1c4d67b595ff75c`) completed successfully on 2026-12-24. Release CMake configuration, strict-warning compilation, regression tests, demonstration, and job cleanup all succeeded. Combined with the local GNU C++ 14.2.0 Release build, CTest 1/1, ten checks, and demo verification recorded above, Project 65 is complete.
