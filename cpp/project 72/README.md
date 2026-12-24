# C++ Project 72 — ByteUnique

## Summary

ByteUnique removes duplicate byte values while preserving the order of their first appearances. It is a small, reusable C++20 library for stable byte deduplication. The implementation handles the complete byte domain (0–255), including NUL and 0xFF, without modifying its input.

Example:

```text
Input:  04 04 09 04 02 09 FF 00
Output: 04 09 02 FF 00
```

## Architecture and working structure

- `include/codec/byte_unique.hpp`: public API declaration.
- `src/byte_unique.cpp`: fixed 256-entry seen table and stable filtering loop.
- `src/main.cpp`: deterministic hexadecimal demonstration.
- `tests/test_byte_unique.cpp`: always-active regression checks.
- `CMakeLists.txt`: standalone C++20 build and CTest integration.

Data flow:

1. Receive a const byte vector.
2. Initialize 256 flags to false.
3. Visit bytes from left to right.
4. Convert each byte to an index in [0, 255].
5. If its flag is false, set it and append the byte.
6. Return the filtered vector.

## Beginner-to-advanced explanation

A duplicate is a byte value that has already appeared earlier. “Stable” means the output order is determined by each value's first occurrence, not by numeric sorting.

For input `[3, 1, 3, 2, 1]`, the first 3 is kept, the first 1 is kept, the next 3 is skipped, the first 2 is kept, and the final 1 is skipped. The result is `[3, 1, 2]`.

The byte type has exactly 256 possible values. A fixed `std::array<bool, 256>` therefore gives constant-time membership checks without hashing, allocations for a set, or third-party dependencies. Casting each `std::uint8_t` to `std::size_t` makes the array index explicit and safe.

The function accepts a const reference and creates a new result, so caller-owned input is unchanged. Reserving at most the input length avoids repeated vector growth; the result may use less capacity than that reservation.

## Complexity

For n input bytes and u distinct values:

- Time: O(n), because every input byte is examined once.
- Seen-table storage: O(256), a fixed constant.
- Result storage: O(u) elements (reserved capacity is at most O(n)).
- Input mutation: none.

## Build and run — click-by-click

### Linux / macOS

1. Install a C++20 compiler (GCC 10+ or Clang 12+) and CMake 3.20+.
2. Open a terminal in `cpp/project 72`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/byte_unique_demo`.

### Windows (Visual Studio)

1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in `cpp/project 72`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\byte_unique_demo.exe`.

Expected output:

```text
input=8 unique=5 bytes=04 09 02 FF 00
```

## Tests

Thirteen always-active checks cover empty input, a single byte, all-repeated and all-distinct data, stable ordering, values 0 and 255, separated duplicates, longer groups, a 16-value sequence, endpoint preservation, all 256 possible byte values, idempotence, and input immutability. The checks do not depend on `assert`, so they remain active in Release builds.

## Verification record

**Local verification (2026-12-24):**
- GNU C++ 14.2.0, CMake Release configuration.
- Strict warnings: `-Wall -Wextra -Wpedantic -Werror`.
- Build completed successfully.
- CTest: 1/1 test passed.
- Regression executable: 13 checks passed.
- Demo output matched the expected output above.

**Hosted verification (2026-12-24):** GitHub Actions run #1 (`51584218796`) completed successfully. The `build-test` job reported success for Release configuration, strict-warning compilation, regression tests, demonstration, and job completion. [View the successful workflow](https://github.com/saurabh224s/first-github-practice/actions/runs/51584218796).

## Scope and limitations

ByteUnique operates on in-memory byte vectors. It does not interpret text encodings, normalize Unicode, sort values, or read files. It preserves bytes exactly and treats each byte as an independent value.
