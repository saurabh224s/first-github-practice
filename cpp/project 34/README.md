# C++ Project 34 — TempForge

TempForge is a local C++20 command-line temperature converter for Celsius (C), Fahrenheit (F), and Kelvin (K). It converts through Kelvin as a common intermediate representation and rejects values below absolute zero and non-finite numeric input.

## Architecture

CLI arguments -> strict numeric parsing (`std::from_chars`) -> scale validation -> Kelvin conversion -> absolute-zero check -> destination conversion -> formatted output. Conversion is constant-time and uses constant auxiliary space.

## Build and run

1. Open a terminal in `cpp/project 34`.
2. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build --parallel`.
4. Test: `ctest --test-dir build --output-on-failure`.
5. Run: `./build/tempforge 100 C F`.
6. Expected output: `100.00 C = 212.00 F`.

On Windows with Visual Studio, run `build\\Release\\tempforge.exe 100 C F`.

## Beginner to advanced

Celsius and Fahrenheit differ in both scale size and zero point, so a simple multiplier is insufficient. Kelvin provides a shared absolute scale: C to K adds 273.15; F to K subtracts 32, multiplies by 5/9, then adds 273.15. The destination conversion reverses those relationships. The CLI uses `std::from_chars` to reject trailing junk and locale-dependent parsing. Validation occurs before output, and absolute zero is the physical lower bound.

## Scope

Supports integer or decimal finite values and single-letter scale codes C/F/K. It does not support Rankine, localized decimal separators, weather services, or unit-bearing input strings. CLI display rounds to two decimal places.

## Verification status

The first implementation and CMake/CTest scaffold are committed. Tests have not yet been executed in this environment; do not treat the scaffold's help-path check as full functional verification.
