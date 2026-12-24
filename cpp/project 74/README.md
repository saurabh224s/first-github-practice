# C++ Project 74 — ByteIntersection

## Summary
ByteIntersection computes the multiset intersection of two sorted byte sequences. Each value appears in the result as many times as the smaller of its two input frequencies. Inputs are never modified; unsorted input is rejected.

## Architecture and working structure
- `include/codec/byte_intersection.hpp`: public API and sorted-input contract.
- `src/byte_intersection.cpp`: sortedness validation and two-pointer intersection.
- `src/main.cpp`: deterministic hexadecimal demonstration.
- `tests/test_byte_intersection.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone C++20 build and CTest registration.

Data flow: validate both inputs; compare current values; advance the iterator holding the smaller value; on equality append once and advance both; stop when either input is exhausted.

## Beginner-to-advanced explanation
Think of two sorted shopping lists. If the current item on the left is smaller, it cannot match the current or any later item on the right, so advance left. If right is smaller, advance right. When they match, record one copy and advance both lists. This naturally handles duplicates: a value is emitted only when both lists still have an occurrence, so the output count is the minimum of the two input counts.

The implementation validates the precondition with `std::is_sorted`, then performs a linear two-pointer scan. Reserving at most the smaller input length gives a safe upper bound for the output. Const references and a separate result preserve both inputs.

## Complexity
For input lengths n and m: sortedness validation O(n+m), intersection scan O(n+m), total time O(n+m), output storage O(min(n,m)), and O(1) auxiliary working storage.

## Build and run — click-by-click
### Linux / macOS
1. Install GCC 10+ or Clang 12+, and CMake 3.20+.
2. Open a terminal in `cpp/project 74`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`
4. Build: `cmake --build build --parallel`
5. Test: `ctest --test-dir build --output-on-failure`
6. Run: `./build/byte_intersection_demo`

### Windows (Visual Studio)
1. Install Visual Studio's Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 74`.
3. Configure: `cmake -S . -B build`
4. Build: `cmake --build build --config Release --parallel`
5. Test: `ctest --test-dir build -C Release --output-on-failure`
6. Run: `build\\Release\\byte_intersection_demo.exe`

Expected output: `intersection=02 02 05`

## Tests
Twelve always-active checks cover empty inputs, either input empty, disjoint values, identical inputs, duplicate multiplicities, one-sided duplicate counts, byte boundaries 0/255, partial overlap, input immutability, and rejection of unsorted left or right input.

## Scope and limitations
Inputs must already be sorted in nondecreasing order. This is a multiset intersection (duplicates are retained up to the minimum frequency), not a set intersection, and it does not sort inputs automatically.

## Verification record

GitHub Actions ByteIntersection run #2 (run ID `51614768761`, head commit `fc22596778258500786b339a7aa3fae6f6822406`) completed successfully on 2026-12-24. The Release configuration, strict-warning build, CTest regression suite, demonstration, and job completion all passed. The preceding run #1 (`51614723377`) failed during the regression step; the newline-literal correction was committed in `fc22596778258500786b339a7aa3fae6f6822406`, and run #2 passed against that corrected source. The project is complete; Project 75 has not started.
