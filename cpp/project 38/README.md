# C++ Project 38 — BitCountKit

BitCountKit is a dependency-free C++20 library and command-line tool for common 64-bit bit-counting operations. It reports population count (number of set bits), leading zero count, and trailing zero count, and exposes Hamming distance for two values through its reusable API.

## Quick start
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitcountkit 15
# value=15 set_bits=4 leading_zeros=60 trailing_zeros=0
```
For Visual Studio generators, build with `cmake --build build --config Release` and run `build\Release\bitcountkit.exe 15`.

## Features
- C++20 `std::popcount`, `std::countl_zero`, and `std::countr_zero`.
- Hamming distance using XOR followed by population count.
- Strict unsigned 64-bit decimal CLI parsing.
- Defined zero behavior: leading/trailing zero counts are 64.
- CMake 3.20+, CTest, strict GNU/Clang warnings, no third-party dependencies.

## Architecture
- `include/bitcountkit/bit_count.hpp`: reusable public API.
- `src/bit_count.cpp`: C++20 bit operations.
- `src/main.cpp`: argument parsing and CLI output.
- `tests/test_bit_count.cpp`: always-active regression checks.
- `CMakeLists.txt`: library, CLI, and test targets.

## Beginner-to-advanced explanation
**Beginner:** A bit is a binary digit, either 0 or 1. Population count tells how many 1 bits are present. For example, decimal 13 is binary 1101, so its population count is 3.

**Intermediate:** Hamming distance counts positions where two bit strings differ. XOR produces a 1 at exactly those positions, so `popcount(a ^ b)` gives the distance.

**Advanced:** C++20 bit operations define portable semantics while allowing compilers to select efficient hardware instructions. For a 64-bit unsigned value, leading/trailing-zero functions return 64 when the input is zero. These operations are constant-time at the API level for a fixed-width integer. Do not assume a particular CPU instruction is emitted; inspect optimized assembly if performance characteristics matter.

## Click-by-click run guide
### Linux / macOS
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 38`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/bitcountkit 15`.
8. Confirm `set_bits=4`, `leading_zeros=60`, and `trailing_zeros=0`.

### Windows
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 38`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\bitcountkit.exe 15`.
7. Confirm the same three counts.

## Scope and limitations
The CLI accepts one unsigned decimal 64-bit value. Hamming distance is available through the library API. This project does not parse arbitrary binary strings or inspect files.
