# C++ Project 34 — TempForge

TempForge is a local-first C++20 command-line temperature converter for Celsius (C), Fahrenheit (F), and Kelvin (K). It converts through Kelvin as a common intermediate representation and rejects values below absolute zero, non-finite numbers, malformed numeric input, and unknown scales.

## Features and example

```sh
./build/tempforge 100 C F
# 100.00 C = 212.00 F
```

Supported scale codes are uppercase `C`, `F`, and `K`. The CLI accepts finite integer or decimal values and displays two digits after the decimal point. Invalid input prints a diagnostic to standard error and exits with status 2.

## Architecture and working structure

1. The CLI checks that exactly three arguments were supplied.
2. `std::from_chars` parses the numeric token and requires the entire token to be consumed.
3. The program validates both one-character scale codes.
4. The source value is converted to Kelvin.
5. The Kelvin value is checked for finiteness and against absolute zero.
6. The destination scale is calculated and the result is formatted.

All conversions are constant-time and use constant auxiliary storage. Kelvin is the intermediate scale because it has an absolute zero and makes the conversion graph simple.

## Mathematics

- Celsius to Kelvin: `K = C + 273.15`
- Fahrenheit to Kelvin: `K = (F - 32) × 5 / 9 + 273.15`
- Kelvin to Celsius: `C = K - 273.15`
- Kelvin to Fahrenheit: `F = (K - 273.15) × 9 / 5 + 32`

## Beginner-to-advanced explanation

Start with the idea that Celsius and Fahrenheit have different zero points and different step sizes. Converting through Kelvin separates the problem into two small operations: convert the input to an absolute scale, then convert that absolute value to the requested output scale.

At an intermediate level, notice that numeric parsing is deliberately strict: `std::from_chars` must consume the entire input, so strings such as `12C` are rejected. `std::isfinite` prevents NaN and infinities from entering the arithmetic. The scale validation checks string length before reading a character, avoiding accidental acceptance of inputs such as `Celsius`.

At an advanced level, the program checks the computed Kelvin value as well as the original number. This also catches arithmetic overflow from extremely large finite input values. The physical lower bound is inclusive: exactly -273.15 °C is valid, while lower temperatures are rejected. Display rounding is separate from the internal double-precision calculation.

## Click-by-click run guide

### Linux / macOS

1. Install a C++20 compiler, CMake 3.20 or newer, and Git using your system package manager.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 34`.
4. Configure the Release build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Compile: `cmake --build build --parallel`.
6. Run the tests: `ctest --test-dir build --output-on-failure`.
7. Convert 100 °C to Fahrenheit: `./build/tempforge 100 C F`.
8. Try an invalid value: `./build/tempforge -274 C K`; the program should report below absolute zero and exit with status 2.

### Windows (Visual Studio generator)

1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Clone the repository and check out `development/project-series`.
3. Open PowerShell in `cpp/project 34`.
4. Configure: `cmake -S . -B build`.
5. Build: `cmake --build build --config Release --parallel`.
6. Test: `ctest --test-dir build -C Release --output-on-failure`.
7. Run: `build\\Release\\tempforge.exe 100 C F`.

## Automated regression coverage

CTest runs 15 CLI scenarios: all six directed scale conversions, same-scale conversion, the exact absolute-zero boundary, below-absolute-zero rejection, non-numeric and non-finite values, trailing numeric junk, unknown and multi-character scales, and missing arguments. The test script checks exit status, standard output, and diagnostics.

## Scope and limitations

TempForge does not support Rankine, localized decimal separators, unit-bearing strings, weather services, or Unicode scale names. Scale codes are case-sensitive. Output is rounded to two decimal places. The tool is an educational scalar converter, not a scientific measurement package with configurable precision or uncertainty propagation.

## Verification record

A GNU C++ 14.2.0 Release build with `-Wall -Wextra -Wpedantic -Werror` completed locally after the functional test suite was added. CTest passed 1/1, exercising all 15 CLI regression scenarios. The first hosted run of the expanded suite exposed a multi-character newline literal under warnings-as-errors; that source defect was corrected in commit `bf69e09ce5d870d18f713f0a67120b5024d0ed83`. GitHub Actions TempForge run #6 (ID `50962870431`, corrected source commit `bf69e09ce5d870d18f713f0a67120b5024d0ed83`) completed successfully on 2026-12-22. The build-test job passed Release configuration, strict-warning compilation, CTest, the Celsius-to-Fahrenheit smoke check, and absolute-zero rejection. The earlier failed run #5 (ID `50962795709`) caught the newline-literal defect; it was fixed before run #6. The earlier hosted Run #1 (ID `50954077399`) passed only the original scaffold checks and is not being represented as proof of the expanded suite.
