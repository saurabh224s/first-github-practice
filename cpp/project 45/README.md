# C++ Project 45 — AlignKit

AlignKit is a dependency-free C++20 library and command-line utility for aligning unsigned 64-bit values to power-of-two boundaries.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/alignkit up 13 8
./build/alignkit down 13 8
./build/alignkit check 128 64
```

Expected outputs are `16`, `8`, and `yes`.

## Summary and scope

- `up`: smallest aligned value greater than or equal to the input.
- `down`: greatest aligned value less than or equal to the input.
- `check`: whether the value is already aligned.
- Alignment must be a nonzero power of two.
- Arithmetic is checked; align-up overflow is reported instead of wrapping.
- Uses unsigned 64-bit integers and only the C++ standard library.

## Architecture and working structure

- `include/alignkit/align.hpp`: reusable public API.
- `src/align.cpp`: checked alignment algorithms.
- `src/main.cpp`: strict decimal parsing and CLI dispatch.
- `tests/test_align.cpp`: 13 always-active regression checks.
- `CMakeLists.txt`: library, CLI, and CTest targets.

For a power-of-two alignment `a`, the remainder is `value & (a - 1)`. Align-down clears the low remainder bits with `value & ~(a - 1)`. Align-up adds `a - remainder` only after checking that the addition cannot exceed UINT64_MAX. The power-of-two requirement is validated before using the mask.

## Beginner-to-advanced explanation

**Beginner:** Alignment means choosing a nearby multiple of a boundary. For example, aligning 13 to 8 gives 16 when rounding up and 8 when rounding down.

**Intermediate:** A power of two has exactly one set bit. Therefore `alignment - 1` is a low-bit mask: for alignment 8 (binary 1000), the mask is 7 (0111). AND with this mask finds the remainder.

**Advanced:** Mask-based alignment works for unsigned values when the alignment is a nonzero power of two. The implementation checks that invariant and explicitly guards the align-up addition against unsigned overflow. The API uses `std::optional` to distinguish invalid alignment or overflow from a valid numeric result.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler.
2. Clone the repository and switch to branch `development/project-series`.
3. Open a terminal in `cpp/project 45`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run `./build/alignkit up 13 8`; expected output: `16`.
8. Run `./build/alignkit down 13 8`; expected output: `8`.
9. Run `./build/alignkit check 128 64`; expected output: `yes`.
10. Run `./build/alignkit up 18446744073709551615 2`; it should reject overflow with exit code 2.
11. Run `./build/alignkit up 13 3`; it should reject a non-power-of-two alignment with exit code 2.
12. Run `./build/alignkit check 10 0`; it should reject zero alignment with exit code 2.

### Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 45`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\alignkit.exe up 13 8`; expected output: `16`.

## Verification record

Project 45 is complete. GitHub Actions run #2 (`51134681030`) and run #3 (`51134789367`) both completed successfully on 2026-12-22. In each run, the Release CMake configuration, strict-warning build, CTest regression suite, align-up/down/check CLI examples, overflow rejection, and invalid-alignment rejection all reported success. The final job and checkout cleanup steps also completed successfully. No separate local execution is claimed.
