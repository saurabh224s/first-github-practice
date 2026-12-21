# ArgCraft — C++ Project 28

ArgCraft is a dependency-free C++20 command-line argument parser with a greeting example. It supports required --name/-n, bounded --times/-t, boolean --loud/-l, both separate and --option=value values, positional arguments, and the conventional -- end-of-options marker. Duplicate options, unknown options, missing values, empty names, and invalid repeat counts are rejected with a diagnostic and exit code 2.

## Features

- --name Ada, -n Ada, --name=Ada, and -n=Ada
- --times 2, -t 2, --times=2, and -t=2 (range 1–100)
- --loud / -l
- Positional arguments before or after --
- Strict integer parsing with std::from_chars
- Duplicate detection for every supported option

## Build and run

1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in this directory.
3. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
4. Build: cmake --build build --parallel.
5. Test: ctest --test-dir build --output-on-failure.
6. Run: ./build/argcraft_cli --name Ada --times 2 --loud (Windows: build\Release\argcraft_cli.exe --name Ada --times 2 --loud).

Expected output:

~~~text
HELLO, ADA!
HELLO, ADA!
~~~

See SUMMARY.md, ARCHITECTURE.md, LEARNING_GUIDE.md, and RUN_GUIDE.md for the project overview, design, learning path, and detailed run steps.
