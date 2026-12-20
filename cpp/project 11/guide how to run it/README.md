# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer. Free options include GCC, Clang, and the CMake command-line tools.

## Build
1. Open the repository in VS Code, CLion, Visual Studio, or your file manager.
2. Open a terminal in `cpp/project 11/project`.
3. Configure a Release build:
   ```sh
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   ```
4. Compile:
   ```sh
   cmake --build build --parallel
   ```
5. Run the tests:
   ```sh
   ctest --test-dir build --output-on-failure
   ```

## Run
- File: `./build/bytecount sample.txt` (Windows: `build\\Release\\bytecount.exe sample.txt` with a Visual Studio generator).
- Standard input: `printf 'one two\\nthree\\n' | ./build/bytecount -`.
- Missing argument or unreadable file: expect a diagnostic and exit code 2.

Expected sample totals: 14 bytes, 2 newline characters, and 3 words.
