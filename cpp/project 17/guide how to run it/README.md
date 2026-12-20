# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer.

## Linux / macOS
1. Open Terminal and enter `cpp/project 17/project`.
2. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build --parallel`.
4. Test: `ctest --test-dir build --output-on-failure`.
5. Encode text: `./build/hexcodec-cli encode Hello`.
6. Decode text: `./build/hexcodec-cli decode 48656c6c6f`.

## Windows (PowerShell)
1. Open PowerShell in the project directory.
2. Configure: `cmake -S . -B build`.
3. Build: `cmake --build build --config Release`.
4. Test: `ctest --test-dir build -C Release --output-on-failure`.
5. Encode: `./build/Release/hexcodec-cli.exe encode Hello`.

Expected encoding is `48656c6c6f`. Invalid mode, odd-length hex, or non-hex digits return exit code 2.
