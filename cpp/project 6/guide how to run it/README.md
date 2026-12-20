# Click-by-Click Run Guide

## 1. Install tools
- **Windows:** install Visual Studio 2022 with the “Desktop development with C++” workload and CMake 3.20+.
- **macOS:** install Xcode Command Line Tools using `xcode-select --install`; install CMake using its official installer or Homebrew.
- **Ubuntu/Debian:** run `sudo apt update && sudo apt install build-essential cmake`.

## 2. Get the project
Open the repository, select branch `development/project-series`, open `cpp/project 6`, and download the repository ZIP or clone the branch. Navigate into `cpp/project 6/project` in your terminal. Quote paths containing spaces.

## 3. Configure and build
From the `project` folder:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
On Windows, use the “x64 Native Tools Command Prompt for VS 2022” if CMake cannot find the compiler.

## 4. Run the sample
From the `project` folder:
```bash
./build/jsonscope_cli ../sample.json
``
On Windows with a multi-configuration generator, run `build\\Release\\jsonscope_cli.exe ..\\sample.json`.

## 5. Validate your own file
Replace the sample path with your JSON file. Exit code 0 means valid, 1 means invalid JSON, and 2 means usage or file-opening error.

## 6. Run automated tests
```bash
ctest --test-dir build --output-on-failure
```
For Visual Studio multi-configuration builds, use `ctest --test-dir build -C Release --output-on-failure`.
