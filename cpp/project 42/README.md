# C++ Project 42 — BitParity

BitParity is a dependency-free C++20 utility that reports the parity of an unsigned 64-bit integer: whether its binary representation contains an even or odd number of set bits.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitparity 7
```

The final command prints `odd`. Running `./build/bitparity 15` prints `even`.

## Summary and scope

- Counts set bits using the C++20 `std::popcount` operation.
- Exposes a small reusable library API: `parity` and `has_odd_parity`.
- Accepts one unsigned decimal 64-bit integer in the CLI.
- Rejects negative, overflowing, partially parsed, and missing input.
- Uses only the C++ standard library; no third-party runtime dependency.
- This is a parity calculator, not an error-correcting code or cryptographic primitive.

## Architecture and working structure

- `include/bitparity/bit_parity.hpp`: public API.
- `src/bit_parity.cpp`: parity calculation using `std::popcount`.
- `src/main.cpp`: strict decimal parsing and CLI output.
- `tests/test_bit_parity.cpp`: ten always-active regression checks.
- `CMakeLists.txt`: library, executable, and CTest target.

Input flows through strict parsing into the library. The library computes the population count modulo two. A result of zero means even parity; one means odd parity. The algorithm is O(1) for a fixed 64-bit word and uses O(1) extra space; the standard-library operation may map to a hardware instruction where supported.

## Beginner-to-advanced explanation

**Beginner:** A set bit is a binary digit equal to 1. Count the set bits. If the count is divisible by two, parity is even; otherwise it is odd. For example, binary `111` has three set bits, so its parity is odd.

**Intermediate:** The population count is the number of set bits. Parity is `popcount(value) % 2`. The implementation uses bitwise AND with one to keep only the low bit of the count.

**Advanced:** C++20 `std::popcount` is defined for unsigned integer types. The API therefore accepts `std::uint64_t`, avoiding signed-representation concerns. Parsing uses `std::from_chars` and checks both the error code and complete token consumption. This rejects inputs such as `12x`, `-1`, and values above `UINT64_MAX`.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler (GCC 10+ or Clang 12+).
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 42`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Run tests: `ctest --test-dir build --output-on-failure`.
7. Run `./build/bitparity 7`; expected output: `odd`.
8. Run `./build/bitparity 15`; expected output: `even`.
9. Try `./build/bitparity -1`; it should reject the input and exit with status 2.

### Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell in `cpp\project 42`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\bitparity.exe 7`; expected output: `odd`.

## Verification record

Built the committed implementation with a C++20 compiler using `-Wall -Wextra -Wpedantic -Werror`. The regression executable reported `10 regression checks passed`. CLI checks returned `odd` for input `7`, `even` for input `15`, and rejected `-1` with exit status 2. GitHub Actions BitParity run #1 (run ID `51094212722`, source commit `3e0b84439f49f77cac3b2967a70db98e41365e6d`) completed successfully on 2026-12-22. Its `build-test` job passed Release CMake configuration, strict-warning compilation, CTest, odd/even CLI checks, and negative-input rejection. Project 42 is complete.
