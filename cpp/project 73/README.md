# C++ Project 73 — ByteMerge

## Summary
ByteMerge merges two already-sorted byte vectors into one sorted vector. It retains duplicates, handles the full byte range 0–255, and never mutates its inputs. Unsorted input is rejected with `std::invalid_argument`; a combined size that exceeds the result vector's maximum capacity is rejected with `std::length_error`.

## Architecture and working structure
- `include/codec/byte_merge.hpp`: public API and documented error conditions.
- `src/byte_merge.cpp`: sortedness validation, capacity guard, and two-pointer merge.
- `src/main.cpp`: deterministic hexadecimal demonstration.
- `tests/test_byte_merge.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone C++20 build and CTest registration.

Data flow: validate both inputs; ensure their combined length is representable by the result vector; compare current elements; append the smaller (left wins ties); append the remaining suffix; return the merged vector.

## Beginner-to-advanced explanation
Imagine two decks of cards already arranged from smallest to largest. Compare their top cards, move the smaller one to the output, and advance only that deck. Repeat until one deck is empty; the other deck's remainder is already sorted. Choosing the left item on equality is deterministic and retains every duplicate.

The sorted-input precondition is checked with `std::is_sorted`. Before adding the lengths, the implementation checks `right.size() <= result.max_size() - left.size()`; this avoids overflowing the capacity calculation and rejects a result the vector cannot represent. The merge uses two iterators and O(n+m) comparisons. The result reserves n+m elements to avoid repeated vector growth. Const references and a separate result preserve caller data.

## Complexity
For input lengths n and m: validation O(n+m), merge O(n+m), total time O(n+m), output storage O(n+m), and O(1) auxiliary working storage beyond the result.

## Build and run — click-by-click
### Linux / macOS
1. Install GCC 10+ or Clang 12+, and CMake 3.20+.
2. Open a terminal in `cpp/project 73`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`
4. Build: `cmake --build build --parallel`
5. Test: `ctest --test-dir build --output-on-failure`
6. Run: `./build/byte_merge_demo`

### Windows (Visual Studio)
1. Install Visual Studio's Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 73`.
3. Configure: `cmake -S . -B build`
4. Build: `cmake --build build --config Release --parallel`
5. Test: `ctest --test-dir build -C Release --output-on-failure`
6. Run: `build\Release\byte_merge_demo.exe`

Expected output: `merged=01 02 03 03 03 07 09 FF`

## Tests
Twelve always-active checks cover empty inputs, either side empty, interleaving, duplicates within/across inputs, equal-only inputs, byte boundaries 0/255, either input having the remaining suffix, input immutability, and rejection of unsorted left or right input.

## Verification record

**Local verification (2026-12-24):** The updated implementation was configured and built in Release mode with GNU C++ 14.2.0 and `-Wall -Wextra -Wpedantic -Werror`. CTest passed 1/1, the regression executable reported 12 checks passed, and the demo printed `merged=01 02 03 03 03 07 09 FF`. The run included the new capacity-overflow guard. The overflow branch itself is not practically inducible with ordinary in-memory vectors and is protected by a pre-addition max-size check.

**Hosted CI:** The first workflow attempt built successfully and passed CTest, but the demonstration step failed because the shell command did not quote the project-directory path containing a space. The workflow command was corrected to quote the executable path. GitHub Actions ByteMerge run #7 (`51614461330`) completed successfully on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed. The corrected workflow is verified green.

## Scope and limitations
This is an in-memory merge primitive, not an external sorting tool. It does not sort inputs automatically, deduplicate values, or merge files/streams. Inputs must be sorted in nondecreasing byte order.
