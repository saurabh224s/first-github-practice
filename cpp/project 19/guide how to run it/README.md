# CidrCalc click-by-click run guide

## Requirements
Install a C++20 compiler (GCC 11+, Clang 14+, or a recent MSVC) and CMake 3.20+. These are free tools.

## Build
1. Open the repository in VS Code, CLion, or your preferred editor.
2. Open a terminal at the repository root.
3. Enter the project build directory command:

   ```sh
   cmake -S "cpp/project 19/project" -B build/cidrcalc -DCMAKE_BUILD_TYPE=Release
   cmake --build build/cidrcalc --parallel
   ```

4. Run the automated tests:

   ```sh
   ctest --test-dir build/cidrcalc --output-on-failure
   ```

## Run examples
From the repository root:

```sh
./build/cidrcalc/cidrcalc-cli 192.168.1.130/24
./build/cidrcalc/cidrcalc-cli 10.20.30.0/27 10.20.30.17
./build/cidrcalc/cidrcalc-cli 10.20.30.0/27 10.20.31.1
```

On Windows, run `build\cidrcalc\Release\cidrcalc-cli.exe` (Visual Studio generator) or the executable path produced by your generator.

## Expected first example
The first command reports network `192.168.1.0`, broadcast `192.168.1.255`, prefix `/24`, 256 total addresses, and 254 usable hosts.

Invalid input prints an error and exits with status 2. CidrCalc is an offline calculator and does not require administrator privileges or network access.
