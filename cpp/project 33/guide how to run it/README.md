# Click-by-click run guide

## Linux (Ubuntu/Debian)
1. Install tools: sudo apt update && sudo apt install build-essential cmake.
2. Open a terminal in cpp/project 33.
3. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
4. Build: cmake --build build --parallel.
5. Test: ctest --test-dir build --output-on-failure.
6. Run: ./build/durationkit_cli 1h30m15s250ms.

## Windows (Visual Studio Build Tools)
1. Install Visual Studio Build Tools with the Desktop development with C++ workload and CMake.
2. Open Developer PowerShell in the project directory.
3. Configure: cmake -S . -B build.
4. Build: cmake --build build --config Release.
5. Test: ctest --test-dir build -C Release --output-on-failure.
6. Run: build/Release/durationkit_cli.exe 1h30m15s250ms.

Expected output: 5415250 ms (1h30m15s250ms). Try malformed input such as 1m2h; the CLI should print a diagnostic and return exit code 2.
