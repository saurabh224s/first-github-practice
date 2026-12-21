# Click-by-click run guide
1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open the `cpp/project 30` folder in VS Code or another editor.
3. Open a terminal in that folder.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Encode sample text: `printf 'aaabcc' | ./build/runpack_cli encode - > sample.rle`.
8. Decode it: `./build/runpack_cli decode sample.rle`.
9. Compare: `printf 'aaabcc' | cmp - <(./build/runpack_cli decode sample.rle)` (Bash).
10. On Windows PowerShell use `build\\Release\\runpack_cli.exe` and redirect binary output to files.
If CMake cannot find a compiler, install/configure GCC, Clang, or Visual Studio C++ Build Tools and rerun step 4. Do not print arbitrary encoded bytes directly to a terminal.
