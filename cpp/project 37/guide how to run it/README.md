# Click-by-click run guide — Adler32Kit

## Prerequisites
Install Git, CMake 3.20+, and a compiler with C++20 support (GCC 10+, Clang 12+, or recent MSVC).

## Linux / macOS
1. Open Terminal.
2. Clone the repository: git clone https://github.com/saurabh224s/first-github-practice.git
3. Enter the repository: cd first-github-practice
4. Switch branch: git switch development/project-series
5. Enter project: cd "cpp/project 37"
6. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
7. Build: cmake --build build --parallel
8. Test: ctest --test-dir build --output-on-failure
9. Run: ./build/adler32kit Wikipedia
10. Confirm output: 11E60398

## Windows PowerShell
1. Clone the repository and switch to development/project-series.
2. Enter cpp\project 37.
3. Run cmake -S . -B build.
4. Run cmake --build build --config Release.
5. Run ctest --test-dir build -C Release --output-on-failure.
6. Run build\Release\adler32kit.exe Wikipedia.
7. Confirm output 11E60398.

## Additional example
Run ./build/adler32kit 123456789 (Windows executable path as above). Expected output: 091E01DE.
