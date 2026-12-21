# Click-by-click run guide

## Linux / macOS

1. Install a C++20 compiler, CMake 3.20+, and Git using your distribution/package manager.
2. Open a terminal and clone the repository: `git clone https://github.com/saurabh224s/first-github-practice.git`.
3. Enter the branch: `cd first-github-practice` then `git switch development/project-series`.
4. Enter the project directory: `cd 'cpp/project 31'`.
5. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
6. Compile: `cmake --build build --parallel`.
7. Run tests: `ctest --test-dir build --output-on-failure`.
8. Encode text: `printf 'hello' | ./build/base64kit_cli encode -` (prints `aGVsbG8=`).
9. Decode: `printf 'aGVsbG8=' | ./build/base64kit_cli decode -` (prints `hello`).
10. Encode a file: `./build/base64kit_cli encode sample/input.txt`.
11. Decode a file into binary output: `./build/base64kit_cli decode encoded.txt > restored.bin`.

## Windows

1. Install Visual Studio 2022 with the Desktop development with C++ workload, CMake, and Git.
2. Clone the repository and switch to `development/project-series`.
3. Open PowerShell in `cpp/project 31`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --config Release`.
6. Test: `ctest --test-dir build -C Release --output-on-failure`.
7. Run `build\\Release\\base64kit_cli.exe encode sample\\input.txt`.
8. To decode a saved Base64 file, run `build\\Release\\base64kit_cli.exe decode encoded.txt > restored.bin`.

The CLI takes exactly two arguments: `encode|decode` and a file path or `-` for standard input. Malformed encoded data exits with status 2. Whitespace is not ignored. Base64 is not encryption; do not use it to protect secrets.
