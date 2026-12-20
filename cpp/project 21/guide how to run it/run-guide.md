# Click-by-click run guide

## Requirements
Install a free C++20 toolchain and CMake 3.20 or newer (GCC or Clang on Linux/macOS, or Visual Studio 2022 with the C++ workload on Windows).

## Terminal steps
1. Open the repository folder in VS Code or your preferred editor.
2. Choose **Terminal → New Terminal**.
3. Ensure the terminal is at the repository root (the folder containing README.md).
4. Configure: `cmake -S "cpp/project 21/project" -B build/bytesketch -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build/bytesketch --parallel`.
6. Test: `ctest --test-dir build/bytesketch --output-on-failure`.
7. Analyze the sample: `./build/bytesketch/bytesketch-cli "cpp/project 21/project/sample/example.txt"`.
8. Analyze standard input: `printf 'hello' | ./build/bytesketch/bytesketch-cli -`.
9. Pass a binary file path in quotes to inspect it without changing it.

On Windows, the executable is typically under build/bytesketch/Release for Visual Studio generators; other generators may place it directly in build/bytesketch.

## Expected output
The report contains bytes, printable_ascii, whitespace_ascii, zero_bytes, and entropy_bits_per_byte. Entropy is printed to six decimal places.

## Troubleshooting
If CMake cannot find a compiler, install/enable the C++ workload or GCC/Clang. If configuration fails, verify CMake 3.20+ and C++20 support. If a file cannot be opened, check its path and read permissions.
