# Click-by-click run guide

## Linux (Ubuntu/Debian)
1. Install a compiler and CMake: `sudo apt update && sudo apt install build-essential cmake`.
2. Open a terminal in the `cpp/project 32` directory.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Test: `ctest --test-dir build --output-on-failure`.
6. Encode: `printf 'hello world' | ./build/uricodec_cli encode -`.
7. Decode: `printf '%s' 'hello%20world' | ./build/uricodec_cli decode -`.

## Windows (Visual Studio Build Tools)
1. Install Visual Studio Build Tools with the Desktop development with C++ workload and install CMake.
2. Open Developer PowerShell in the project directory.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\\Release\\uricodec_cli.exe encode sample\\input.txt`.

To verify malformed input, pipe `%G0` into decode; the CLI should report an invalid hexadecimal escape and exit with code 2.
