# PathWeave click-by-click run guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer. GNU C++, Clang, or MSVC are suitable. No paid tools or third-party runtime libraries are required.

## Linux
1. Open a terminal.
2. Change directory to `cpp/project 26/project`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Run tests: `ctest --test-dir build --output-on-failure`.
6. Normalize a path: `./build/pathweave 'docs/./guide//start.md'`.
7. Try a rejected path: `./build/pathweave '../outside'` (expected exit code 2).

## Windows (Visual Studio)
1. Open PowerShell in `cpp/project 26/project`.
2. Configure: `cmake -S . -B build`.
3. Build: `cmake --build build --config Release`.
4. Test: `ctest --test-dir build -C Release --output-on-failure`.
5. Run: `./build/Release/pathweave.exe 'src\\lib\\..\\main.cpp'`.

## Expected examples
- `docs/./guide//start.md` → `docs/guide/start.md`
- `src\\lib\\..\\main.cpp` → `src/main.cpp`
- `a/../../secret` → error: path escapes the logical root

If configuration fails, confirm CMake and the compiler are on PATH. If compilation fails, verify that the compiler supports C++20. Run the test command from the project directory after a successful build.
