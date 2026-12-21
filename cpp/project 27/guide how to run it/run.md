# Click-by-click run guide

1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in the `cpp/project 27` directory.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --parallel`.
5. Run tests: `ctest --test-dir build --output-on-failure`.
6. Check the sample: `./build/delimcheck_cli samples/example.txt` (Windows multi-config: `build\\Release\\delimcheck_cli.exe samples\\example.txt`).
7. Try invalid input: `printf '([)]' | ./build/delimcheck_cli`; the expected exit code is 1.

If CMake cannot find a compiler, install a C++20-capable toolchain and reopen the terminal. If the sample path fails, confirm the current directory is the project root. Reported offsets are bytes, not visual columns.
