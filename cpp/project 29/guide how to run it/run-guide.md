# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer. No third-party package is needed.

## Linux
1. Open a terminal.
2. Change directory to `cpp/project 29`.
3. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Run `cmake --build build --parallel`.
5. Run `ctest --test-dir build --output-on-failure`.
6. Run `./build/filestamp sample/example.txt`.
7. Try stdin: `printf 'hello' | ./build/filestamp -`.

## Windows (Visual Studio Developer PowerShell)
1. Open the project folder in File Explorer.
2. Choose **Open in Terminal** (Developer PowerShell with CMake available).
3. Run `cmake -S . -B build`.
4. Run `cmake --build build --config Release`.
5. Run `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\filestamp.exe sample\example.txt`.

## Troubleshooting
- If CMake cannot find a compiler, install a C++20 toolchain and reopen the terminal.
- If the file cannot be opened, check the path and permissions.
- The fingerprint is intentionally not a cryptographic security check.
