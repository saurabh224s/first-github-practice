# ArgCraft — C++ Project 28

ArgCraft is a small C++20 command-line argument parser with a working greeting example. It supports required `--name/-n`, bounded repeat count `--times/-t`, boolean `--loud/-l`, positional arguments, and the conventional `--` end-of-options marker. Unknown options and missing or invalid values are rejected with a non-zero exit code.

## Build and run

1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in this directory.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/argcraft_cli --name Ada --times 2 --loud` (Windows: `build\Release\argcraft_cli.exe --name Ada --times 2 --loud`).

Expected output:
```text
HELLO, ADA!
HELLO, ADA!
```

## Architecture

The CLI converts `argv` into strings. The parser walks the arguments once, recognizes options, validates values, and returns either an `Options` value or a diagnostic. The application formats output separately from parsing.

## Learning path

- Beginner: understand `argc/argv`, strings, vectors, and boolean flags.
- Intermediate: follow the parser's single-pass state machine and use `std::from_chars` for strict integer parsing.
- Advanced: extend the option specification, add duplicate detection for every option, and test option-value edge cases.

## Current limitations

This first increment does not yet support `--name=value`, generic option registration, help generation, or duplicate detection for `--times`. These are tracked as follow-up work. No test result is claimed until CI or a local compiler run is recorded.
