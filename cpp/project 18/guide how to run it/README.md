# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer. Both are free tools.

## Build
1. Open the repository on GitHub and select branch `development/project-series`.
2. Open `cpp/project 18/project/` and note the CMake project root.
3. Clone the repository locally, or download the branch ZIP.
4. Open a terminal in `cpp/project 18/project/`.
5. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
6. Run `cmake --build build --parallel`.
7. Run `ctest --test-dir build --output-on-failure`.

## Run
- Linux/macOS: `./build/csvpeek-cli sample/people.csv`
- Windows PowerShell: `.uild\Release\csvpeek-cli.exe sample/people.csv`
- Standard input: `cat sample/people.csv | ./build/csvpeek-cli -` (PowerShell: `Get-Content sample/people.csv | .\build\Release\csvpeek-cli.exe -`).

The first output column is the number of fields in the row; subsequent columns contain the parsed values. If a file cannot be opened or CSV quoting is malformed, the program prints a diagnostic and exits with status 2.
