# WordWeaver — Click-by-Click Run Guide

## Requirements
Install a C++20 compiler and CMake (free options include GCC, Clang, and CMake).

## Build
1. Open a terminal in the `project` directory.
2. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. Run `cmake --build build`.
4. Run `ctest --test-dir build --output-on-failure`.

## Run with a file
1. Keep the sample at `sample/notes.txt`.
2. From the `project` directory, run `./build/wordweaver sample/notes.txt` (Windows: `build\\Release\\wordweaver.exe sample\\notes.txt`).
3. Read the alphabetically ordered word/count pairs.

## Run with a pipe
Run `printf 'Hello hello world' | ./build/wordweaver -` (PowerShell: `Write-Output 'Hello hello world' | .\\build\\Release\\wordweaver.exe -`).

## Troubleshooting
- If CMake is missing, install it and reopen the terminal.
- If compilation fails, verify the compiler supports C++20.
- Exit code 2 means incorrect command-line usage; exit code 1 means an input or read error.
