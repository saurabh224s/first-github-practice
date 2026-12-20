# DirAtlas — Click-by-Click Run Guide
## Requirements
Install a C++20 compiler (GCC 11+, Clang 14+, or a recent MSVC) and CMake 3.20+. These are free tools. No package download is needed by the project.
## Linux / macOS
1. Open Terminal.
2. Clone the repository and enter the branch:
   `git clone https://github.com/saurabh224s/first-github-practice.git`
   `cd first-github-practice`
   `git switch development/project-series`
3. Enter `cpp/project 14/project`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Run tests: `ctest --test-dir build --output-on-failure`.
7. Inspect the sample folder: `./build/diratlas-cli sample`.
8. Inspect recursively: `./build/diratlas-cli . --recursive`.
## Windows (Visual Studio 2022)
1. Install the free Visual Studio Community edition with the Desktop development with C++ workload, plus CMake.
2. Open PowerShell in the `cpp/project 14/project` directory.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `./build/Release/diratlas-cli.exe sample`.
## Arguments and exit codes
`diratlas-cli <directory> [--recursive]`
- Exit 0: inventory completed.
- Exit 1: requested root or filesystem operation failed.
- Exit 2: usage or option error.
The tool only reads filesystem metadata; it does not modify files.
