# C++ Project 76 — ByteSymmetricDifference

## Summary
ByteSymmetricDifference computes the sorted multiset symmetric difference of two byte sequences. For each byte value, its output frequency is the absolute difference between its frequencies in the two inputs. Inputs must already be sorted; duplicates are meaningful.

Example: left = `01 02 02 03 05 08`, right = `02 04 05 05` produces `01 02 03 04 05 08`.

## Architecture and working structure
- `include/codec/byte_symmetric_difference.hpp`: reusable C++20 API.
- `src/byte_symmetric_difference.cpp`: sortedness validation and two-pointer frequency comparison.
- `src/main.cpp`: deterministic hexadecimal demonstration.
- `tests/test_byte_symmetric_difference.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone build and CTest registration.
- `.github/workflows/byte-symmetric-difference.yml`: hosted build/test workflow.

The scan emits values unique to either side directly. When values match, it counts each equal-value run and emits only the excess multiplicity from the side with more occurrences.

## Beginner-to-advanced explanation
Think of two sorted inventories. Values appearing on only one side are retained. When the same value appears in both inventories, pair off matching copies; only unmatched copies remain. This is a multiset symmetric difference, not a set operation: if the left side has three copies and the right side has one, two copies remain.

The two-pointer scan advances monotonically. Equal-value runs are counted together, avoiding repeated pairwise comparisons for duplicates. The API validates nondecreasing order and throws `std::invalid_argument` for unsorted input. Neither input is modified.

## Complexity
Sortedness validation and the merge-style scan take O(n + m) time. Output storage is O(n + m) in the worst case. The scan uses O(1) auxiliary state beyond the returned vector.

## Build and run — click-by-click

### Linux / macOS
1. Install GCC 10+ or Clang 12+ and CMake 3.20+.
2. Open a terminal in `cpp/project 76`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/byte_symmetric_difference_demo`.

### Windows
1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 76`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\byte_symmetric_difference_demo.exe`.

Expected demo: `symmetric_difference=01 02 03 04 05 08 `.

## Tests
Twelve always-active checks cover empty inputs, one empty side, disjoint/identical inputs, duplicate frequency imbalance in either direction, byte boundaries 0 and 255, partial overlap, input immutability, and unsorted-input rejection.

## Scope and limitations
This project requires pre-sorted input and does not sort. It computes absolute frequency differences, not ordinary set symmetric difference and not arithmetic subtraction. Project 76 is complete following the verification recorded below. Project 77 has not started.


## Verification record

GitHub Actions ByteSymmetricDifference run #2 (run ID `51633783542`, commit `4d415922f8c3d0edbd8220294108052dea494607`) completed successfully on 2026-12-24. The `build-test` job completed with conclusion `success`: Release CMake configuration, strict-warning compilation, CTest regression suite, demonstration, and job cleanup all passed. I also independently compiled a matching source/test snapshot with GNU C++ 14.2.0 using `-std=c++20 -Wall -Wextra -Wpedantic -Werror`; all 12 regression checks passed and the demo printed `symmetric_difference=01 02 03 04 05 08`. Project 76 is complete; Project 77 has not started.
