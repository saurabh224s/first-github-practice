# CacheCraft — Click-by-Click Run Guide

## Requirements
Install a C++20 compiler and CMake 3.20 or newer.
- Windows: install Visual Studio Community with **Desktop development with C++**, plus CMake (or use the CMake bundled with Visual Studio).
- macOS: install Xcode Command Line Tools with `xcode-select --install`, then install CMake using Homebrew or the official installer.
- Ubuntu/Debian: run `sudo apt update` then `sudo apt install build-essential cmake`.

## 1. Get the project
1. Open the repository on GitHub.
2. Select branch `development/project-series`.
3. Open `cpp/project 5/project/`.
4. Download the repository ZIP using **Code → Download ZIP**, or clone the repository and switch to the branch:
   ```bash
   git clone https://github.com/saurabh224s/first-github-practice.git
   cd first-github-practice
   git switch development/project-series
   ```
5. Open a terminal in `cpp/project 5/project`.

## 2. Configure and build
Run these commands from the project folder:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```
On Windows with a multi-configuration generator, use `cmake --build build --config Release --parallel` and run `build/Release/cachecraft.exe`.

## 3. Run the program
Linux/macOS:
```bash
./build/cachecraft --capacity 3
``
Windows (multi-config):
```powershell
.\build\Release\cachecraft.exe --capacity 3
``
Try the following commands at the CacheCraft prompt:
```text
SET user Saurabh
GET user
SET language C++20
SIZE
DEL user
GET user
EXIT
``
The GET after DEL should print `(missing)`.

## 4. Run automated tests
```bash
ctest --test-dir build --output-on-failure
``
Windows multi-config:
```powershell
ctest --test-dir build -C Release --output-on-failure
``

## 5. Understand the test
The test uses an injected fake monotonic clock, so TTL expiration is verified without waiting in real time. It also checks LRU eviction, updates, deletion, capacity validation, empty keys, and invalid TTL values.

## 6. Troubleshooting
- If CMake cannot find a compiler, install the C++ build tools and reopen the terminal.
- If CMake is too old, upgrade to 3.20 or newer.
- If the build directory is stale after changing compilers, delete `build` and configure again.
- If a command is not recognized, check that the terminal is in the project folder and that the build completed.
