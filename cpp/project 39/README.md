# C++ Project 39 — BitFieldKit

BitFieldKit is a dependency-free C++20 library and CLI for extracting and inserting unsigned bit fields in a 64-bit value. It validates ranges and field width before shifting, including the full-width 64-bit edge case.

## Quick start
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitfieldkit extract 218 1 3
# 5
./build/bitfieldkit insert 0 4 4 10
# 160
```
On Windows multi-configuration generators, build with `cmake --build build --config Release` and run `build\\Release\\bitfieldkit.exe`.

## Features
- Extract a field using a zero-based bit offset and width from 1 through 64.
- Insert a field while preserving all unrelated bits.
- Reject ranges outside the 64-bit value and field values that do not fit.
- Leave the caller's output unchanged on failure.
- Strict unsigned decimal parsing, C++20, CMake 3.20+, CTest, no third-party dependencies.

## Architecture and working structure
- `include/bitfieldkit/bit_field.hpp`: reusable extraction/insertion API.
- `src/bit_field.cpp`: range validation, masks, and bit operations.
- `src/main.cpp`: CLI parsing, diagnostics, and output.
- `tests/test_bit_field.cpp`: always-active regression checks.
- `sample.txt`: reproducible CLI examples.
- `CMakeLists.txt`: library, CLI, and test targets.

Data flow: parse unsigned input → validate offset/width → construct a width-safe mask → shift/mask or replace the field → print result. Complexity is O(1) time and O(1) auxiliary space for fixed-width integers.

## Beginner-to-advanced explanation
**Beginner:** Binary numbers contain bits numbered from zero at the right. A bit field is a consecutive group of bits. Extracting reads that group; inserting replaces it.

**Intermediate:** To extract, shift the requested field down to bit zero and AND it with a mask. For width 4, the mask is binary 1111. To insert, clear the destination bits and OR in the shifted field.

**Advanced:** Shifting a 64-bit integer by 64 is undefined in C++, so the implementation handles width 64 separately. It also validates `offset <= 64 - width` before shifting, avoiding overflow in range arithmetic. Output references are only assigned after all validation succeeds.

## Click-by-click run guide
### Linux / macOS
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 39`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run `./build/bitfieldkit extract 218 1 3`; expect `5`.
8. Run `./build/bitfieldkit insert 0 4 4 10`; expect `160`.

### Windows
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\\project 39`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\\Release\\bitfieldkit.exe extract 218 1 3`.
7. Confirm output `5`.

## Verification record
The first hosted GitHub Actions run (#1, run ID `51021789454`) configured and compiled the Release build with strict warnings, but CTest exposed an incorrect expected value in the neighbor-preservation regression: clearing bits 4–7 of `0xffff` yields `0xff0f`, not `0xf00f`. The implementation was correct; the test expectation was corrected in commit `3b66239e5b70a5668d829671caf57a8dbc2d6eab`.

After that correction, I rebuilt the fetched repository source locally with GNU C++ 14.2.0 in Release mode. Compilation succeeded, CTest passed 1/1 (all 10 checks), and the CLI smoke checks returned `5` for extraction and `160` for insertion. A workflow-triggering commit `2668e39228ca302f34a80b1b671ff4ef83095064` was pushed, but GitHub's workflow-run lookup has not yet returned a run for that commit. Hosted verification therefore remains pending; the project is still active.

## Scope and limitations
The utility operates on unsigned 64-bit values and decimal CLI input. Offsets are zero-based from the least-significant bit. It does not define signed bit-field semantics, byte ordering, or serialization formats.


### CI hardening increment — 2026-12-22

The BitFieldKit workflow was hardened in commit `358c28d407ebe6fc1cc70bd3a686dbeefbad50d7`: executable paths containing the project-directory space are now quoted, and hosted checks additionally cover full-width 64-bit extraction, invalid-range exit code 2, and oversized-field rejection (exit code 2). The workflow file was fetched back and inspected after the commit. GitHub's commit-to-workflow lookup has not yet returned a BitFieldKit run for this commit, so these new workflow checks are pending and are not reported as passed. The previously recorded local Release/CTest verification remains valid for the corrected source and regression suite.
