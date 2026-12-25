# C++ Project 88 — BytePositions

## Summary

BytePositions builds an occurrence index for every possible byte value. Each of the 256 buckets stores the ascending input positions at which that byte occurs. After one build, callers can retrieve all positions for a byte in constant time (excluding the cost of reading the returned list).

Example: for `2A 10 2A FF 10 2A 00 FF`, byte `2A` occurs at `[0, 2, 5]`, byte `FF` at `[3, 7]`, and byte `55` is absent.

## Architecture and working structure

- `include/codec/byte_positions.hpp`: public `PositionLists` type and `build`/`find` API.
- `src/byte_positions.cpp`: one-pass direct-address index construction.
- `src/main.cpp`: runnable demonstration.
- `tests/test_byte_positions.cpp`: always-active regression checks.
- `CMakeLists.txt`: C++20 library, demo, and CTest target.
- `.github/workflows/byte-positions.yml`: hosted Release build and regression workflow.

Data flow:

```text
read-only byte span
       |
       v
initialize 256 vectors
       |
       v
scan positions from 0 to n-1
       |
       v
append each position to bucket[value]
       |
       v
return 256-bucket occurrence index
       |
       v
O(1) bucket lookup for later queries
```

## Beginner-to-advanced explanation

### 1. What problem does it solve?

A frequency table tells how many times a byte occurs, but not where. This index stores every position, so a caller can answer questions such as “where are all the `0x2A` bytes?” without scanning the original data again.

### 2. Direct addressing

A byte has exactly 256 values, from 0 through 255. The byte value itself is a safe bucket index: `index[42]` stores all positions of byte 42. No hashing, sorting, or key comparison is needed.

### 3. Why are positions already sorted?

`build` visits input positions in increasing order and appends each position to its byte's vector. Therefore every bucket is naturally ascending. There is no extra sort step.

### 4. API and ownership

`build(std::span<const std::uint8_t>)` accepts vectors, arrays, and other contiguous byte storage without copying the input. It returns an owning `std::array<std::vector<std::size_t>, 256>`. `find` returns a const reference to one bucket. That reference remains valid while the index remains alive and unmodified; do not retain it beyond the index lifetime.

### 5. Complexity and trade-offs

For `n` input bytes and `k` occurrences of a queried byte:

- Build time: O(n), one pass.
- Bucket lookup: O(1).
- Iterating returned positions: O(k).
- Storage: O(n + 256) entries, plus vector capacity overhead.
- Input copying: none.

Compared with Project 87's first/last/frequency summary, this stores more information and uses memory proportional to the number of input bytes. In exchange, it answers all-position queries without rescanning.

### 6. Correctness invariant

After processing input positions `[0, i)`, each bucket contains exactly the positions smaller than `i` whose input byte equals that bucket's value, in ascending order. Appending position `i` to exactly one bucket preserves the invariant. At completion, every input position appears in exactly one bucket.

## Public API

```cpp
namespace byte_positions {
using PositionLists = std::array<std::vector<std::size_t>, 256>;
PositionLists build(std::span<const std::uint8_t> values);
const std::vector<std::size_t>& find(
    const PositionLists& index, std::uint8_t value) noexcept;
}
```

## Click-by-click run guide

### Prerequisites

Install Git, CMake 3.20+, and a C++20 compiler (GCC 10+, Clang 12+, or a recent MSVC toolset).

1. Open a terminal (Windows: PowerShell; macOS: Terminal; Linux: your terminal application).
2. Clone the repository and select the development branch:

   ```bash
   git clone https://github.com/saurabh224s/first-github-practice.git
   cd first-github-practice
   git switch development/project-series
   ```
3. Configure the project:

   ```bash
   cmake -S "cpp/project 88" -B "cpp/project 88/build" -DCMAKE_BUILD_TYPE=Release
   ```
4. Build it:

   ```bash
   cmake --build "cpp/project 88/build" --parallel
   ```
5. Run the regression suite:

   ```bash
   ctest --test-dir "cpp/project 88/build" --output-on-failure
   ```
6. Run the demonstration:

   Linux/macOS:

   ```bash
   "cpp/project 88/build/byte_positions_demo"
   ```

   Windows PowerShell (multi-configuration Visual Studio generator):

   ```powershell
   & "cpp/project 88/build/Release/byte_positions_demo.exe"
   ```

Expected output:

```text
byte=0x2A count=3 positions=0,2,5
byte=0xFF count=2 positions=3,7
byte=0x55 count=0 positions=none
```

Platform setup: Ubuntu/Debian users can install `g++ cmake git` from apt; macOS users can install Xcode Command Line Tools and CMake; Windows users can install Visual Studio Community with “Desktop development with C++” and CMake, or use a C++20-capable MinGW/LLVM toolchain.

## Regression coverage

15 always-active checks cover all 256 buckets, empty input, absent values, byte values 0 and 255, repeated values, exact ascending positions, singleton input, all-identical input, vector/span compatibility, and input immutability. The checks do not depend on `assert`, so they remain active in Release builds.

## Verification record

Local verification was performed with GNU C++ 14.2.0 and CMake 3.31.6 Release. Configuration and strict-warning compilation (`-Wall -Wextra -Wpedantic -Werror`) succeeded; CTest passed 1/1, the regression executable reported 15 checks passed, and the demonstration output matched the examples. Hosted GitHub Actions BytePositions run #3 (run ID `51769830218`, head commit `115d1a0b8b5d8330d8b57f391473614797f6bd33`) succeeded on 2026-12-25: Release configuration, strict-warning build, CTest, demonstration, and job completion all passed. The first hosted attempt exposed an incorrectly escaped test macro, and the next attempt exposed an unquoted executable path containing a space; both issues were corrected and the final run succeeded. Project 88 is complete; Project 89 has not started.
