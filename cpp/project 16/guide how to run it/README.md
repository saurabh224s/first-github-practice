# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer.

## Linux / macOS
1. Open Terminal and enter `cpp/project 16/project`.
2. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build --parallel`.
4. Test: `ctest --test-dir build --output-on-failure`.
5. Convert 255 to hexadecimal: `./build/radixkit-cli 255 16`.
6. Convert -42 to binary: `./build/radixkit-cli -42 2`.

## Windows (PowerShell)
1. Open PowerShell in the project directory.
2. Configure: `cmake -S . -B build`.
3. Build: `cmake --build build --config Release`.
4. Test: `ctest --test-dir build -C Release --output-on-failure`.
5. Run: `./build/Release/radixkit-cli.exe 255 16`.

Expected output for the hexadecimal example is `ff`. Invalid decimal values and bases outside 2–36 return exit code 2.
