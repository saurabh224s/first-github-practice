# Click-by-click run guide

## Requirements
Install a C++20 compiler (GCC 11+, Clang 14+, or a recent MSVC), CMake 3.20+, and Git. No external libraries are needed.

## Windows (Visual Studio)
1. Open the repository on GitHub and select branch `development/project-series`.
2. Click **Code → Download ZIP**, extract it, then open the extracted folder.
3. Open PowerShell in `cpp/project 9/project`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Run `ctest --test-dir build -C Release --output-on-failure`.
7. Hash a file: `build\Release\hashtrail.exe hash sample.txt`.
8. Verify it: `build\Release\hashtrail.exe verify sample.txt <64-character-digest>`.

## macOS
1. Install Xcode Command Line Tools with `xcode-select --install`; install CMake if needed.
2. Open Terminal and change directory to `cpp/project 9/project`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build -j`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/hashtrail hash sample.txt` and then `./build/hashtrail verify sample.txt <digest>`.

## Linux (Ubuntu/Debian)
1. Open Terminal.
2. Install tools: `sudo apt update && sudo apt install build-essential cmake git`.
3. Change directory to `cpp/project 9/project`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build -j2`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/hashtrail hash sample.txt`.
8. Copy the 64-character digest and run `./build/hashtrail verify sample.txt <digest>`.

A successful verification prints `OK`. A changed file prints `MISMATCH` and returns exit code 1. Invalid commands, malformed digests, and unreadable files return exit code 2.
