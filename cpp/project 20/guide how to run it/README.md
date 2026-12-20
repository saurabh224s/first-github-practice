# GlobScout — click-by-click run guide

## Requirements
Install a C++20 compiler, CMake 3.16 or newer, and Git. The project uses only the C++ standard library. On Ubuntu/Debian:
```sh
sudo apt update
sudo apt install build-essential cmake git
```

## 1. Get the repository
1. Open the repository on GitHub.
2. Select branch `development/project-series`.
3. Click **Code**, copy the HTTPS URL, and open a terminal.
4. Run:
```sh
git clone https://github.com/saurabh224s/first-github-practice.git
cd first-github-practice
git switch development/project-series
```

## 2. Configure and build
From the repository root:
```sh
cmake -S "cpp/project 20/project" -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```
CMake creates `globscout-cli` and `globscout-tests` in the build directory.

## 3. Run examples
Quote the pattern so the shell passes it to GlobScout instead of expanding it first:
```sh
./build/globscout-cli '*.txt' notes.txt image.png report.txt
./build/globscout-cli 'report-??.csv' report-01.csv report-1.csv
./build/globscout-cli 'file\?.txt' 'file?.txt' 'file1.txt'
```
The first command should match `notes.txt` and `report.txt`; the second should match `report-01.csv` only; the third should match the literal-question-mark candidate.

## 4. Run automated tests
```sh
ctest --test-dir build --output-on-failure
```
CTest runs the dependency-free test executable. This guide explains how to run tests; it does not claim a new local run was performed while writing this documentation.

## 5. Check malformed input
A trailing escape is invalid. In a POSIX shell, the following passes one literal backslash as the pattern:
```sh
./build/globscout-cli 'trailing\' value
echo $?
```
The CLI should print an error and return exit status `2`. That failure is expected.

## 6. Explore the code
- Start with `project/include/globscout/glob.hpp` for the public API.
- Read `project/src/main.cpp` for argument handling.
- Read `project/src/glob.cpp` for tokenization and rolling-row dynamic programming.
- Read `project/tests/test_glob.cpp` for edge cases.

On GitHub, click each path in the project directory to open it. For local editing, use any free editor such as VS Code or a terminal editor.
