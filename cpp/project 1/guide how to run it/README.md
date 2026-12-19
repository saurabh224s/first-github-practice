# Guide: Set Up and Run PulseSearch from Zero

## Step 1 — Install tools
- Windows: install Visual Studio 2022 Community with **Desktop development with C++**, plus CMake 3.20+.
- macOS: run `xcode-select --install`, then install CMake.
- Ubuntu/Debian: run `sudo apt update && sudo apt install build-essential cmake`.

Check with `cmake --version` and your compiler version command.

## Step 2 — Get the repository
```sh
git clone -b development/project-series https://github.com/saurabh224s/first-github-practice.git
cd first-github-practice
cd "cpp/project 1/project"
```

## Step 3 — Configure
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

## Step 4 — Build
```sh
cmake --build build --config Release
```

## Step 5 — Test
```sh
ctest --test-dir build --output-on-failure -C Release
```

## Step 6 — Create sample data
Create a folder named sample-notes containing .txt or .md files with text you want to search.

## Step 7 — Run
Linux/macOS:
```sh
./build/pulsesearch ./sample-notes "memory management"
``
Windows (typical Visual Studio generator):
```powershell
.\build\Release\pulsesearch.exe .\sample-notes "memory management"
``

## Troubleshooting
- CMake not found: install CMake and reopen terminal.
- Compiler not found: install the compiler toolchain or use the Visual Studio Developer Command Prompt.
- No documents found: verify the directory and readable .txt/.md files.
- No results: use words that occur in the sample documents.
- Build errors: verify C++20 support and CMake 3.20+.

## Completion checklist
- [ ] Compiler and CMake installed
- [ ] Configure succeeds
- [ ] Build succeeds
- [ ] CTest passes
- [ ] Search returns expected documents