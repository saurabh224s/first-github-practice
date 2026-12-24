# C++ Project 77 — ByteUnion

## Summary
ByteUnion computes the sorted **multiset union** of two byte sequences. For each byte value, the result contains the greater of its two input frequencies. Inputs must be sorted in nondecreasing order; duplicates are meaningful and are not discarded.

Example: left = `01 02 02 03 05 08`, right = `02 04 05 05` produces `01 02 02 03 04 05 05 08`.

## Architecture and working structure
- `include/codec/byte_union.hpp`: reusable C++20 API contract.
- `src/byte_union.cpp`: input validation and two-pointer run/frequency merge.
- `src/main.cpp`: deterministic hexadecimal demonstration.
- `tests/test_byte_union.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone build and CTest registration.
- `.github/workflows/byte-union.yml`: hosted build/test workflow.

The scan emits a run immediately when its value occurs on only one side. When both current values match, it counts both equal-value runs and emits the value `max(left_frequency, right_frequency)` times. The scan never reorders or modifies either input.

## Beginner-to-advanced explanation
A multiset is like an inventory where repeated items matter. A normal set union would keep a value once if it appears anywhere. A multiset union instead keeps enough copies to satisfy whichever input has more copies. If the left list has three `07` bytes and the right has one, the result has three `07` bytes—not four and not one.

The algorithm first checks that both vectors are sorted. It then maintains one iterator per input. The smaller current byte can be copied as a complete run because no later value can be smaller. For equal current bytes, both run lengths are measured and their maximum is appended. Each iterator only moves forward, so each input element is examined a constant number of times.

The API throws `std::invalid_argument` for an unsorted input. Allocation failures from the returned vector are allowed to propagate as standard C++ exceptions. The input vectors remain unchanged.

## Complexity
For input lengths `n` and `m`, validation and merging take O(n + m) time. The result contains at most `n + m` bytes, so output storage is O(n + m). Auxiliary working state is O(1), excluding the returned vector.

## Build and run — click-by-click

### Linux / macOS
1. Install GCC 10+ or Clang 12+ and CMake 3.20+.
2. Open a terminal in `cpp/project 77`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/byte_union_demo`.

### Windows
1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 77`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\\Release\\byte_union_demo.exe`.

Expected demonstration: `union=01 02 02 03 04 05 05 08 `.

## Tests
Thirteen always-active checks cover empty inputs, either empty side, disjoint and identical inputs, mixed values, multiplicity differences in either direction, byte boundaries 0 and 255, equal runs, input immutability, and rejection of unsorted input on either side.

## Scope and limitations
This function expects sorted inputs and deliberately does not sort them. It computes multiset union (maximum frequency), not set union (one copy) and not concatenation (sum of frequencies). It works on raw byte values, not text or Unicode characters.

Project 77 is complete after local and hosted verification. Project 78 is the next sequential project and has not started.


## Verification update — 2026-12-25

A fresh local Release build of the committed implementation was run with GNU C++ 14.2.0 and `-Wall -Wextra -Wpedantic -Werror`. The first compile exposed misleading-indentation diagnostics in the compact equal-run scan. The loops and pointer advances were expanded into explicit blocks in commit `eeb689abfc4725e443d36c039c9329b3b0cd857e`. After that correction, CMake configuration and build succeeded, CTest passed 1/1, the regression executable reported `13 checks passed`, and the demo printed `union=01 02 02 03 04 05 05 08`. The earlier hosted run #2 (`51643225202`) succeeded on the prior source revision. The corrected source revision was verified by GitHub Actions ByteUnion run #3 (`51652345328`, commit `eeb689abfc4725e443d36c039c9329b3b0cd857e`) on 2026-12-24. Its Release configuration, strict-warning build, regression tests, demonstration, and job completion all succeeded. The corrected source is therefore verified locally and in hosted CI. Project 77 is complete; Project 78 has not started.
