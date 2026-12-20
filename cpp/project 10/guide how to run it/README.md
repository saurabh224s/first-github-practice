# Click-by-click run guide
Install a C++20 compiler and CMake 3.20+ (GCC, Clang, or Visual Studio Community are free options).

## Windows
1. Open **Developer PowerShell for VS**.
2. Change directory to `cpp/project 10/project`.
3. Run `cmake -S . -B build -A x64`.
4. Run `cmake --build build --config Release`.
5. Run `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\diffcraft.exe before.txt after.txt`.

## macOS / Linux
1. Open Terminal and change directory to `cpp/project 10/project`.
2. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. Run `cmake --build build --parallel`.
4. Run `ctest --test-dir build --output-on-failure`.
5. Run `./build/diffcraft before.txt after.txt`.

Expected sample: alpha unchanged, beta removed, BETA added, gamma unchanged, delta added. If CMake/compiler is not found, install it and reopen the terminal. If a large input exceeds the cell limit, split it or deliberately raise the API limit after considering memory.
