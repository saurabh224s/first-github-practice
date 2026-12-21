# Project summary — ArgCraft

ArgCraft is a small reusable C++20 command-line argument parser demonstrated by a greeting program. It parses a vector of argument strings into an Options value or a human-readable error. Supported options are required --name/-n, optional bounded repeat count --times/-t (1–100), and boolean --loud/-l. Value options accept separate and equals forms. Positional arguments are retained, and -- ends option parsing.

## Scope and guarantees

- No third-party runtime dependencies; C++ standard library and CMake only.
- Strict integer parsing rejects suffixes, overflow, and values outside 1–100.
- Repeated name, times, or loud options are rejected consistently.
- Empty names, missing values, and unknown options produce diagnostics.
- CLI errors return exit status 2; successful execution returns 0.

## Deliberate limitations

No short-option bundling (such as -lv), generated help, configurable option schema, environment-variable integration, or shell quoting layer is provided. The parser receives already-tokenized argv strings; shell quoting is handled by the operating system/shell before the program starts.
