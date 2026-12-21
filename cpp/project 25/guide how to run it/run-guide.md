# StreamStats — Click-by-Click Run Guide

## Requirements

Install a C++20 compiler and CMake 3.20 or newer. GCC, Clang, and MSVC are suitable. No third-party library is required.

## Linux (Ubuntu/Debian)

1. Open Terminal.
2. Install tools if needed: sudo apt update && sudo apt install -y build-essential cmake.
3. Clone the repository and enter it: git clone https://github.com/saurabh224s/first-github-practice.git then cd first-github-practice.
4. Select the branch: git switch development/project-series.
5. Configure: cmake -S "cpp/project 25/project" -B build-streamstats -DCMAKE_BUILD_TYPE=Release.
6. Build: cmake --build build-streamstats --parallel.
7. Run tests: ctest --test-dir build-streamstats --output-on-failure.
8. Run the sample: ./build-streamstats/streamstats "cpp/project 25/project/sample/numbers.txt".

## Standard input

Run printf '1\n2\n3\n' | ./build-streamstats/streamstats. The mean should be 2.000000.

## Windows (Visual Studio)

1. Install Visual Studio 2022 with the Desktop development with C++ workload and install CMake.
2. Open PowerShell in the cloned repository.
3. Run git switch development/project-series.
4. Configure with cmake -S "cpp/project 25/project" -B build-streamstats.
5. Build with cmake --build build-streamstats --config Release.
6. Test with ctest --test-dir build-streamstats -C Release --output-on-failure.
7. Run build-streamstats\Release\streamstats.exe "cpp/project 25/project/sample/numbers.txt".

## Expected sample output

    count: 8
    mean: 5.000000
    min: 2.000000
    max: 9.000000
    population_variance: 4.000000
    sample_variance: 4.571429

## Troubleshooting

- If CMake cannot find a compiler, install the compiler toolchain and reopen the terminal.
- If configuration uses a stale generator, remove the build directory and configure again.
- Invalid non-empty lines produce a 1-based line-numbered error and exit code 2.
- Empty input is valid and prints a zero count with the other statistics marked n/a.
