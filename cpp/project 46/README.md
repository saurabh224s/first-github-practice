# C++ Project 46 — BitWindow

BitWindow is a dependency-free C++20 library and command-line tool for creating 64-bit masks over a low-bit window or a consecutive bit range.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bitwindow low 4
./build/bitwindow range 4 4
```

Expected masks: `0x000000000000000f` and `0x00000000000000f0`.

## Summary and scope

- `low WIDTH`: set the lowest WIDTH bits.
- `range FIRST WIDTH`: set WIDTH bits beginning at zero-based bit FIRST.
- Valid widths are 1 through 64; a range must fit entirely in bits 0 through 63.
- Results are printed as fixed-width, lowercase hexadecimal.
- Invalid arguments are rejected with exit code 2.
- No third-party dependencies; the library API is reusable.

## Architecture and working structure

- `include/bitwindow/bit_window.hpp`: public optional-returning API.
- `src/bit_window.cpp`: mask construction and range validation.
- `src/main.cpp`: strict decimal parsing, command dispatch, and formatting.
- `tests/test_bit_window.cpp`: 14 always-active regression checks.
- `CMakeLists.txt`: C++20 library, CLI, and CTest targets.

## Beginner-to-advanced explanation

**Beginner:** A bit mask is a number whose binary digits select positions. A width of four selects `1111`, or hexadecimal `0xf`.

**Intermediate:** For widths below 64, the low mask is `(1ULL << width) - 1`. A range mask shifts that low mask left by its starting position. The implementation handles width 64 separately because shifting a 64-bit value by 64 is undefined.

**Advanced:** The API validates `width > 0` and `width <= 64 - first` before shifting. This subtraction-based bound avoids overflow in `first + width`. `std::optional<uint64_t>` distinguishes invalid requests from a valid mask, including an all-ones 64-bit result.

## Click-by-click run guide

### Linux / macOS

1. Install Git, CMake 3.20+, and a C++20 compiler.
2. Clone the repository and switch to `development/project-series`.
3. Open a terminal in `cpp/project 46`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run `./build/bitwindow low 4`; expected: `0x000000000000000f`.
8. Run `./build/bitwindow range 4 4`; expected: `0x00000000000000f0`.
9. Run `./build/bitwindow range 63 1`; expected: `0x8000000000000000`.
10. Run `./build/bitwindow range 63 2`; it should reject the out-of-range request with exit code 2.

### Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in `cpp\project 46`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\bitwindow.exe low 4`.

## Verification record

**Verified:** GitHub Actions BitWindow run #1 (run ID `51159850824`, head commit `55863b4a0b074f878defae4fa33b0fc1ae33b044`) completed successfully on 2026-12-22. The `build-test` job concluded `success`: Release CMake configuration, strict-warning compilation, CTest regression suite, low-mask CLI, range-mask CLI, highest-bit CLI, and invalid-range rejection all passed. Every substantive workflow step and final job cleanup reported success. This is hosted CI evidence; no separate local run is claimed.
