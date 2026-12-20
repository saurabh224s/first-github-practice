# Click-by-click run guide

## Requirements
Install a C++20 compiler (GCC, Clang, or MSVC) and CMake 3.20 or newer.

## Linux / macOS
1. Open Terminal.
2. Change directory to `cpp/project 15/project`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Run tests: `ctest --test-dir build --output-on-failure`.
6. Format the sample at width 40: `./build/textflow-cli 40 sample/example.txt`.
7. Read from standard input: `printf 'one two three four' | ./build/textflow-cli 8 -`.

## Windows (PowerShell)
1. Open PowerShell and enter the project directory.
2. Configure: `cmake -S . -B build`.
3. Build: `cmake --build build --config Release`.
4. Test: `ctest --test-dir build -C Release --output-on-failure`.
5. Run: `./build/Release/textflow-cli.exe 40 sample/example.txt`.

## Expected behavior
Output lines are no wider than the requested width in bytes. Blank source lines remain paragraph separators. A word longer than the width is split into chunks. Invalid widths, missing files, and incorrect argument counts produce exit code 2.
