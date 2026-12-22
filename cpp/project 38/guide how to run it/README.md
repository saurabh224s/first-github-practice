# Click-by-Click Run Guide — BitCountKit

1. Install CMake 3.20 or newer and a C++20 compiler.
2. Clone the repository from GitHub.
3. Check out the `development/project-series` branch.
4. Open the `cpp/project 38` folder in a terminal or PowerShell.
5. Configure the build with `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release` (on Windows, `-DCMAKE_BUILD_TYPE=Release` may be omitted for Visual Studio).
6. Compile with `cmake --build build --parallel` (Windows: add `--config Release`).
7. Run the tests with `ctest --test-dir build --output-on-failure` (Windows: add `-C Release`).
8. Run `./build/bitcountkit 15` or `build\Release\bitcountkit.exe 15`.
9. Check for population count 4, leading zeros 60, trailing zeros 0.

To try the maximum value, run `./build/bitcountkit 18446744073709551615`; expected population count is 64 and both zero counts are 0.
