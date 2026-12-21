# Click-by-click run guide

1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in the repository root.
3. Configure: `cmake -S "cpp/project 22/project" -B build/semverkit -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build/semverkit --parallel`.
5. Test: `ctest --test-dir build/semverkit --output-on-failure`.
6. Compare versions: `./build/semverkit/semverkit-cli 1.2.3-alpha 1.2.3`.
7. Expected output: `less`.
8. Try invalid input: `./build/semverkit/semverkit-cli 01.2.3 1.2.3`; it should print an error and exit with status 2.

On Windows, run the generated executable from the build directory (for example, `build\semverkit\semverkit-cli.exe`).
