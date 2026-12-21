# Click-by-click run guide

## Linux (Ubuntu/Debian)

1. Open a terminal.
2. Install tools if needed: sudo apt update && sudo apt install build-essential cmake.
3. Clone the repository and switch to the development branch: git clone https://github.com/saurabh224s/first-github-practice.git, then cd first-github-practice and git switch development/project-series.
4. Enter the project: cd 'cpp/project 28'.
5. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
6. Compile: cmake --build build --parallel.
7. Run tests: ctest --test-dir build --output-on-failure.
8. Run the example: ./build/argcraft_cli --name Ada --times 2 --loud.
9. Try equals syntax: ./build/argcraft_cli --name=Grace --times=1.
10. Try an error: ./build/argcraft_cli --name Ada --times 0; expect a diagnostic and exit code 2.

## Windows (Visual Studio 2022 or another C++20 toolchain)

1. Install Visual Studio with the Desktop development with C++ workload and install CMake 3.20+ if it is not included.
2. Open PowerShell and clone the repository: git clone https://github.com/saurabh224s/first-github-practice.git.
3. Enter the repository and select the branch: cd first-github-practice; git switch development/project-series.
4. Enter the project: cd 'cpp/project 28'.
5. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
6. Build: cmake --build build --config Release --parallel.
7. Test: ctest --test-dir build -C Release --output-on-failure.
8. Run: build\Release\argcraft_cli.exe --name Ada --times 2 --loud.

## Troubleshooting

- If CMake cannot find a compiler, install/configure a C++20 toolchain and reopen the terminal.
- If CMake is older than 3.20, upgrade it.
- If an executable path differs on your generator, inspect the build directory; multi-configuration generators commonly place Release binaries under build/Release.
- A parser error is printed to stderr and uses exit code 2. A successful greeting uses exit code 0.
