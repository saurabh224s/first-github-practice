# ExprCraft — Click-by-Click Run Guide

## Requirements
Install a C++20 compiler, CMake 3.20+, and a terminal. All tools are free/open-source.

## Linux
1. Open Terminal.
2. Change to the repository directory.
3. Configure: `cmake -S "cpp/project 23/project" -B build -DCMAKE_BUILD_TYPE=Release`.
4. Compile: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/exprcraft-cli "2 + 3 * 4"`.
7. Expected output: `14`.

## Windows
1. Open PowerShell in the repository directory.
2. Run `cmake -S "cpp/project 23/project" -B build`.
3. Run `cmake --build build --config Release`.
4. Run `ctest --test-dir build -C Release --output-on-failure`.
5. Run `./build/Release/exprcraft-cli.exe "(2 + 3) * 4"`.
6. Expected output: `20`.

## Troubleshooting
- If CMake is not found, install CMake and reopen the terminal.
- If the compiler lacks C++20, update to a recent GCC, Clang, or MSVC.
- Quote the expression so the shell passes it as one argument.
- A nonzero exit code indicates invalid input or usage.
