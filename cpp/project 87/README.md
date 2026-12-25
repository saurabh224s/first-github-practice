# C++ Project 87 — ByteIndexMap

## Summary

ByteIndexMap builds a direct-address index for all 256 possible byte values. For each byte it records the first position, last position, and total frequency in an arbitrary input sequence. The input does not need to be sorted. The resulting fixed-size table supports O(1) metadata lookup by byte value.

## Architecture and working structure

- include/codec/byte_index_map.hpp: ByteStats record, fixed 256-entry Index type, and public build API.
- src/byte_index_map.cpp: one-pass direct-address aggregation.
- src/main.cpp: demonstration for present, repeated, and absent byte values.
- tests/test_byte_index_map.cpp: always-active regression checks for empty data, boundaries, duplicates, positions, and array/vector inputs.
- CMakeLists.txt: reusable library, demo, and CTest target.
- .github/workflows/byte-index-map.yml: hosted Release build and test workflow.

### Data flow

    arbitrary byte sequence
             |
             v
      initialize 256 slots
             |
             v
      scan each byte once
             |
             v
      update that byte's slot
       first / last / count
             |
             v
      fixed-size 256-entry index

## Beginner-to-advanced explanation

### 1. Direct addressing

A byte has exactly 256 possible values (0 through 255). Instead of using a map or sorting the data, use the byte value itself as an array index. The slot for byte 42 is always index[42]. This is called direct addressing.

### 2. First, last, and frequency

When a byte is encountered at position i, set first_index only if it is currently empty, always set last_index to i, and increment frequency. A single pass therefore gathers all three statistics.

### 3. Why optional indices?

Position zero is valid, so it cannot represent an absent value. std::optional<size_t> distinguishes an absent byte from a byte first seen at index zero. Frequency zero is a second, convenient absence check.

### 4. Why a fixed array?

The byte domain is known and small. std::array<ByteStats, 256> has predictable storage, no per-key allocation, and constant-time lookup. It avoids hashing overhead and map-node allocation. The trade-off is that it is specialized for byte keys rather than arbitrary integers or strings.

### 5. Correctness and safety

The index starts with all entries default-initialized: empty first/last positions and zero frequency. Every input position is visited exactly once and updates only the slot selected by that byte. Therefore each frequency equals the number of occurrences, first_index is the smallest occurrence position, and last_index is the largest. The input is a read-only span and is never modified. The function is noexcept and uses only fixed-size local storage.

### 6. Complexity

For n input bytes:

- Build time: O(n), one pass.
- Lookup by byte: O(1), one array access.
- Auxiliary storage: O(256), fixed and independent of input length.
- Input copying: none.

The fixed storage is constant for the byte domain. This is especially useful when many queries follow one build.

### 7. Public API

    namespace byte_index_map {
    struct ByteStats {
        std::optional<std::size_t> first_index;
        std::optional<std::size_t> last_index;
        std::size_t frequency{0};
    };
    using Index = std::array<ByteStats, 256>;
    Index build(std::span<const std::uint8_t> values) noexcept;
    }

Example access: index[byte].frequency, index[byte].first_index, and index[byte].last_index. A present value with first_index equal to zero is distinct from an absent value, whose first_index is empty. The table is safe to reuse for multiple lookups after one build.

## Click-by-click run guide

### Prerequisites

Install a C++20 compiler, CMake 3.20 or newer, and Git.

### 1. Clone and select the development branch

    git clone https://github.com/saurabh224s/first-github-practice.git
    cd first-github-practice
    git switch development/project-series

### 2. Configure

    cmake -S "cpp/project 87" -B "cpp/project 87/build" -DCMAKE_BUILD_TYPE=Release

### 3. Build

    cmake --build "cpp/project 87/build" --parallel

### 4. Run tests

    ctest --test-dir "cpp/project 87/build" --output-on-failure

### 5. Run the demo

Linux/macOS:

    "cpp/project 87/build/byte_index_map_demo"

Windows PowerShell:

    & "cpp/project 87/build/Release/byte_index_map_demo.exe"

Expected output:

    byte=0x2a count=3 first=0 last=5
    byte=0xff count=2 first=3 last=7
    byte=0x55 count=0 first=none last=none

### Platform setup notes

- Ubuntu/Debian: install g++ cmake git using the system package manager.
- macOS: install Xcode Command Line Tools and CMake.
- Windows: install Visual Studio Community with Desktop development with C++ and CMake, or use LLVM/MinGW.

## Regression coverage

The suite checks all 256 slots exist, empty-input defaults, byte values 0 and 255, first/last positions, repeated values, absent values, singleton input, all-identical input, vector and std::array compatibility, and input immutability. The CHECK macro remains active in Release builds.

## Verification status

Local GNU C++ 14.2.0 Release configuration and strict-warning build succeeded. CTest passed 1/1, the regression executable reported 27 checks passed, and the demo output was verified. Hosted GitHub Actions ByteIndexMap run #2 (run ID `51755296589`, associated with commit `367c9a2fc5d3f2526e118d69eb7754b396cb50a3`) completed successfully on 2026-12-25. The `build-test` job passed checkout, Release configuration, strict-warning compilation, regression tests, demonstration, and job completion. Project 87 is complete; Project 88 has not started.
