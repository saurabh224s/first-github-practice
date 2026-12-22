# C++ Project 43 — BitFlagKit

BitFlagKit is a dependency-free C++20 library and command-line utility for setting, clearing, toggling, and testing an individual bit in an unsigned 64-bit value.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitflagkit set 0 3
./build/bitflagkit clear 15 1
./build/bitflagkit toggle 8 3
./build/bitflagkit test 8 3
```

Expected outputs are `8`, `13`, `0`, and `set`.

## Summary and scope

- Four operations: set, clear, toggle, and test.
- Zero-based bit positions; bit 0 is the least-significant bit.
- Valid positions are 0 through 63.
- Invalid positions return `std::nullopt` from the library and are rejected by the CLI.
- Strict unsigned decimal parsing; no third-party dependencies.
- This is a bit manipulation helper, not a concurrency-safe atomic flag implementation.

## Architecture and working structure

- `include/bitflagkit/bit_flag.hpp`: optional-returning public API.
- `src/bit_flag.cpp`: validated bitwise operations.
- `src/main.cpp`: CLI parsing, dispatch, and output.
- `tests/test_bit_flag.cpp`: 14 always-active regression checks.
- `CMakeLists.txt`: library, CLI, and CTest target.

The CLI validates the integer and position before dispatch. The library checks the bit index before shifting, preventing undefined behavior from shifting a 64-bit value by 64 or more. Set uses OR, clear uses AND with a complemented mask, toggle uses XOR, and test uses AND.

## Beginner-to-advanced explanation

**Beginner:** A bit is one binary digit. Positions start at zero from the right. For value 8 (binary 1000), bit 3 is set.

**Intermediate:** Build a one-bit mask with `std::uint64_t{1} << position`. OR turns that bit on; AND with the inverse mask turns it off; XOR flips it; AND tests whether it is nonzero.

**Advanced:** Shifting by the width of the promoted operand or more is undefined, so every operation validates `position < 64` before shifting. The API returns `std::optional` to distinguish an invalid index from a valid result of zero or false. The CLI uses `std::from_chars` and requires complete token consumption. Regression checks exercise both valid edge positions (0 and 63) and invalid position 64 for every operation.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 43`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run `./build/bitflagkit set 0 3`; expected output: `8`.
8. Run `./build/bitflagkit clear 15 1`; expected output: `13`.
9. Run `./build/bitflagkit toggle 8 3`; expected output: `0`.
10. Run `./build/bitflagkit test 8 3`; expected output: `set`.
11. Try position 64; the CLI should reject it with exit status 2.

### Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 43`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\bitflagkit.exe set 0 3`; expected output: `8`.

## Verification record

**Local:** Reconstructed the fetched branch source, CMake configuration, and test source in a clean temporary directory using GNU C++ 14.2.0. Release CMake configure and strict-warning build succeeded; CTest passed 1/1 (14 always-active checks). CLI outputs verified: set `8`, clear `13`, toggle `0`, test-set `set`, and test-clear `clear`. Invalid bit position 64 and malformed numeric input both returned exit status 2.

**Hosted:** GitHub Actions BitFlagKit run #3 (run ID `51122712086`) completed successfully on 2026-12-22. The `build-test` job concluded `success`; Release configuration, strict-warning build, CTest, set/clear/toggle/test CLI checks, invalid bit-index rejection, and malformed-number rejection all passed. Every substantive workflow step reported success.

Project 43 is complete. Project 44 has not started.
