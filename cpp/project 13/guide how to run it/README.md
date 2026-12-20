# Click-by-Click Run Guide

## Requirements
Install a C++20 compiler and CMake (free tools such as GCC, Clang, or MSVC are suitable).

## Linux / macOS
1. Open Terminal.
2. Change directory to `cpp/project 13/project`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Run tests: `ctest --test-dir build --output-on-failure`.
6. Search a file: `./build/linescout sample.txt error`.
7. Search standard input: `cat sample.txt | ./build/linescout - error --ignore-case`.

## Windows with Visual Studio Build Tools
1. Open **Developer PowerShell for VS**.
2. Change directory to the project folder.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `./build/Release/linescout.exe sample.txt error`.

## Reading results
Each match is printed as `line-number:original line`. Exit code 0 means matches were found, 1 means no matches, and 2 means invalid arguments or an I/O error.
