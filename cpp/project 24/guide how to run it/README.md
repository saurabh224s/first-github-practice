# RangeForge — Click-by-Click Run Guide
## Requirements
Install a C++20 compiler and CMake 3.20 or newer. No package download or third-party library is required.
## Linux
1. Open a terminal.
2. Change directory to `cpp/project 24/project`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Run tests: `ctest --test-dir build --output-on-failure`.
6. Run: `./build/rangeforge "9-12, 1-3, 3-5, 20, 18-19"`.
7. Expected output: `1-5, 9-12, 18-20`.
8. Try stdin: `printf '8,1-4,3-6\n' | ./build/rangeforge`.
## Windows (PowerShell)
1. Open PowerShell and enter the same project directory.
2. Configure: `cmake -S . -B build`.
3. Build: `cmake --build build --config Release`.
4. Test: `ctest --test-dir build -C Release --output-on-failure`.
5. Run: `./build/Release/rangeforge.exe "9-12, 1-3, 3-5"`.
## Troubleshooting
If CMake cannot find a compiler, install a C++20 toolchain and reopen the terminal. If configuration fails, check that CMake is at least 3.20. Invalid ranges return exit code 2 and print an explanation to standard error.
