# C++ Project 64 — ByteKth

## Summary
ByteKth returns the value at a one-based rank when unsigned bytes are ordered from largest to smallest. Rank 1 is the maximum. It uses C++20 and the standard library only.

## Architecture and working structure
The public API validates the requested rank, copies the input to preserve caller ownership, then uses `std::nth_element` with a descending comparator. The element at index `k - 1` is the requested order statistic; the other elements do not need to be fully sorted.

```text
Application
  -> kth_largest(values, k)
      -> validate 1 <= k <= size
      -> copy input
      -> nth_element with greater<byte>
      -> return element at k - 1
```

## Beginner-to-advanced explanation
A sorted list can answer a rank query, but sorting every value does more work than necessary. Selection algorithms rearrange values so the element at a chosen position is the same value it would occupy in a fully sorted sequence. `std::nth_element` places the requested element at that position without sorting either side.

The API uses a one-based rank because people naturally ask for the “1st largest” or “3rd largest”. Internally, C++ iterators are zero-based, so the selected position is `k - 1`. Duplicates count as separate positions. For example, the values 9, 9, 7 have the first-largest value 9 and second-largest value 9.

Invalid ranks (zero or greater than the input size) and empty-input queries return `std::nullopt`. The input is passed by const reference and copied before partitioning, so it is never modified.

## Complexity
- Expected selection time: O(n) (the standard algorithm specifies average linear complexity).
- Additional storage: O(n) for the defensive copy.
- No full sort is performed.
- Values are unsigned bytes (0–255).

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal (Windows users may use PowerShell or Developer Command Prompt).
3. Change directory to `cpp/project 64`.
4. Configure a Release build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Compile: `cmake --build build --config Release --parallel`.
6. Run tests: `ctest --test-dir build --output-on-failure -C Release`.
7. Run the demo: `./build/byte_kth_demo` (Windows: `build\Release\byte_kth_demo.exe`).

## Expected demonstration
```text
2nd-largest=33
```

## Verification record
Implementation, demo, and ten regression checks are included. Verification is pending until the committed source is built and the test executable and CI workflow have actually run. Do not interpret the expected demonstration above as execution evidence.

## Verification record

Verified on 2026-12-24. A local GNU C++20 strict-warning compile (`-O2 -Wall -Wextra -Wpedantic -Werror`) executed the regression binary: **10 checks passed**. The local demo executed and printed `2nd-largest=33`. GitHub Actions run #1 (run ID `51508437435`, commit `bf7ef18d7541d39d611c78e3ca69c6092f39330f`) completed successfully: Release CMake configuration, strict-warning build, regression tests, demonstration, and job cleanup all passed. This combines local compiler/test evidence with hosted CMake/CTest workflow evidence.
