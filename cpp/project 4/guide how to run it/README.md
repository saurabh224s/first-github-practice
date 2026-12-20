# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer. No external libraries are needed.

## Windows (Visual Studio)
1. Install Visual Studio Community and select **Desktop development with C++**.
2. Install CMake if it was not included.
3. Open **Developer PowerShell for VS** from the Start menu.
4. Change directory to the project folder, quoting the path because it contains spaces: `cd "path\to\cpp\project 4\project"`.
5. Configure: `cmake -S . -B build -A x64`.
6. Build: `cmake --build build --config Release`.
7. Test: `ctest --test-dir build -C Release --output-on-failure`.
8. Inspect: `build\Release\tabularforge.exe inspect sample.csv`.
9. Filter: `build\Release\tabularforge.exe filter sample.csv city Pune pune-only.csv`.

## macOS
1. Open Terminal.
2. Install command-line tools with `xcode-select --install` if needed; install CMake with `brew install cmake` if missing.
3. Change directory into `cpp/project 4/project`.
4. Configure and build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Inspect: `./build/tabularforge inspect sample.csv`.
7. Filter: `./build/tabularforge filter sample.csv city Pune pune-only.csv`.

## Linux (Ubuntu/Debian)
1. Open Terminal.
2. Install tools: `sudo apt update && sudo apt install build-essential cmake`.
3. Change directory into `cpp/project 4/project`.
4. Configure and build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Inspect: `./build/tabularforge inspect sample.csv`.
7. Filter: `./build/tabularforge filter sample.csv city Pune pune-only.csv`.

## Command reference
- `tabularforge inspect FILE.csv` prints column names and row count.
- `tabularforge filter FILE.csv COLUMN EXACT_VALUE [OUTPUT.csv]` selects rows matching one column exactly. Without an output path, CSV is written to the terminal and the match count to standard error.

If a command is not found, check that the build completed and that you are running the executable from the correct build directory. Keep the original input unchanged; filtered output is written separately.
