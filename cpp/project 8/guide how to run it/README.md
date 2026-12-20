# Click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer. No third-party libraries are required.

## Windows (Visual Studio 2022)
1. Install Visual Studio 2022 Community and select **Desktop development with C++** plus CMake tools.
2. Open **Developer PowerShell for VS 2022** from Start.
3. Change directory to `cpp/project 8/project`.
4. Run `cmake -S . -B build -A x64`.
5. Run `cmake --build build --config Release`.
6. Validate: `build\\Release\\inicraft_cli.exe examples\\app.ini`.
7. Read a value: `build\\Release\\inicraft_cli.exe examples\\app.ini --get server port`.
8. Test: `ctest --test-dir build -C Release --output-on-failure`.

## macOS
1. Open Terminal; install command-line tools with `xcode-select --install` if needed.
2. Install CMake with `brew install cmake` if needed.
3. Change directory to `cpp/project 8/project`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build`.
6. Validate: `./build/inicraft_cli examples/app.ini`.
7. Read a value: `./build/inicraft_cli examples/app.ini --get server port`.
8. Test: `ctest --test-dir build --output-on-failure`.

## Ubuntu / Debian Linux
1. Open Terminal.
2. Install tools: `sudo apt update && sudo apt install build-essential cmake`.
3. Change directory to `cpp/project 8/project`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build`.
6. Validate: `./build/inicraft_cli examples/app.ini`.
7. Read a value: `./build/inicraft_cli examples/app.ini --get server port`.
8. Test: `ctest --test-dir build --output-on-failure`.

## Expected output
The sample reports three sections (including the default section) and five keys. Lookup prints `8080`. A duplicate key or malformed section produces a line-numbered diagnostic and exit status 1.
