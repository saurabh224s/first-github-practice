# C++ Project 86 — ByteMultiSearch

## Summary

ByteMultiSearch finds the first occurrence of many query bytes in one sorted byte sequence. It accepts queries in any order and returns one optional zero-based index per query in the original query order. Missing bytes are represented by std::nullopt; repeated queries receive the same first-match index.

Example:

    Values:  01 02 02 02 05 08 0D
    Queries: 08 04 02 0D 00
    Results:  5  -   1  6  -

The project is a dependency-free C++20 library, runnable demonstration, CMake build, and always-active regression suite.

## Architecture and working structure

- include/codec/byte_multi_search.hpp: public span-based API returning vector<optional<size_t>>.
- src/byte_multi_search.cpp: validates sorted input, sorts query indices by query value, and sweeps the values once with a monotonic cursor.
- src/main.cpp: demonstrates unordered queries, misses, and duplicate first-match behavior.
- tests/test_byte_multi_search.cpp: 20 always-active regression checks.
- CMakeLists.txt: library, demo, test executable, and CTest registration.
- .github/workflows/byte-multi-search.yml: hosted Release build, tests, and demonstration.

### Data flow

    sorted values + arbitrary-order queries
                      |
                      v
             validate values order
                      |
                      v
        sort query indices by query byte
                      |
                      v
           monotonic two-pointer sweep
              /                 \
             v                   v
      first matching index    no match
             \                   /
              v                 v
       write optional result at original query index
                      |
                      v
          results preserve input query order

## Beginner-to-advanced explanation

### 1. Why batch search?

Calling a single-item binary search repeatedly is straightforward and costs O(q log n) after validation for q queries and n stored values. When many queries target the same sorted sequence, we can sort the query indices and process both ordered streams together.

### 2. Why sort indices instead of queries?

The caller's query order is part of the API contract. Sorting a copy of indices leaves the query array untouched. Each sorted index tells us which original query is being processed, so the answer can be written directly into its original output slot.

### 3. The monotonic sweep

After query indices are sorted by their byte values, the target never decreases. A single value_index cursor advances while the stored byte is smaller than the current target. It never moves backward. When equality is found, the cursor points at the first occurrence because it only advances over values strictly smaller than the target. Equal subsequent queries reuse that same cursor.

### 4. Correctness intuition

Before each query is handled, all values before value_index are smaller than the current target. The loop advances until either the end is reached or the current value is at least the target. Equality therefore means the cursor is the lower-bound position and hence the first matching index. If the current value is larger or the sequence ended, the target is absent. Writing by the original query index restores the caller's order.

### 5. Input contract and safety

The values span must be sorted in nondecreasing order. The function validates this with std::is_sorted and throws std::invalid_argument on violation, including when there are no queries. Both inputs are std::span<const std::uint8_t>: vectors and arrays are accepted without copying and the function cannot mutate caller data. Empty inputs and all 256 byte values are supported.

### 6. Complexity

Let n be the number of stored values and q the number of queries:

- Sortedness validation: O(n).
- Sorting query indices: O(q log q).
- Monotonic sweep: O(n + q), since the value cursor advances at most n times.
- Total: O(n + q log q) time and O(q) auxiliary storage for the index and result vectors.

For large batches this replaces independent repeated binary searches with one sort and one linear sweep. When q is tiny, repeated binary search may be faster; this project demonstrates the batch-oriented trade-off rather than claiming one strategy is best for every workload.

### 7. Public API

    namespace byte_multi_search {
    std::vector<std::optional<std::size_t>> search_many(
        std::span<const std::uint8_t> values,
        std::span<const std::uint8_t> queries);
    }

The result length always equals the query count. result[i] is the first index of queries[i], or empty when absent.

## Click-by-click run guide

### Prerequisites

Install a C++20 compiler, CMake 3.20 or newer, and Git. These tools are free/open-source except the optional Microsoft compiler distribution.

### 1. Clone and select the development branch

    git clone https://github.com/saurabh224s/first-github-practice.git
    cd first-github-practice
    git switch development/project-series

### 2. Configure from the repository root

    cmake -S "cpp/project 86" -B "cpp/project 86/build" -DCMAKE_BUILD_TYPE=Release

### 3. Build

    cmake --build "cpp/project 86/build" --parallel

### 4. Run regression tests

    ctest --test-dir "cpp/project 86/build" --output-on-failure

### 5. Run the demonstration

Linux/macOS:

    "cpp/project 86/build/byte_multi_search_demo"

Windows PowerShell with a multi-configuration generator:

    & "cpp/project 86/build/Release/byte_multi_search_demo.exe"

Expected output:

    query=8 index=5
    query=4 index=not-found
    query=2 index=1
    query=13 index=6
    query=0 index=not-found

### Platform setup notes

- Ubuntu/Debian: install g++ cmake git using the system package manager.
- macOS: install Xcode Command Line Tools and CMake.
- Windows: install Visual Studio Community with Desktop development with C++ and CMake, or use an installed LLVM/MinGW toolchain.

## Regression coverage

The 20 always-active checks cover empty values and queries, empty stored data with misses, singleton hit/miss, exact and missing values, arbitrary query order, preservation of query order, duplicate stored values, repeated queries, all-equal values, byte boundaries 0 and 255, interior misses, unsorted/descending rejection (including empty queries), input immutability, and std::array compatibility. Checks remain enabled in Release builds.

## Verification record

Local verification used GNU C++ 14.2.0 and CMake Release mode with -Wall -Wextra -Wpedantic -Werror. Configuration and compilation succeeded; CTest passed 1/1; the regression executable reported 20 checks passed; and the demonstration output matched the examples above.

Hosted verification: GitHub Actions ByteMultiSearch run #1 (run ID 51754991353, head commit 46a8af741d79a2aa285b9896031f9fd68332e96e) completed successfully on 2026-12-25. Release configuration, strict-warning compilation, CTest 1/1, and the demonstration all passed. The final documentation update triggers a follow-up workflow run; the root tracker will be finalized after that run is checked.
