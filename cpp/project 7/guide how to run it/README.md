# Click-by-click run guide

## A. Install tools
1. Install a C++20 compiler (GCC 12+, Clang 15+, or a recent Visual Studio with C++ workload).
2. Install CMake 3.20 or newer.
3. Open a terminal (Windows: PowerShell or Developer PowerShell; macOS: Terminal; Linux: your terminal app).

## B. Get the project
1. Open the repository page on GitHub.
2. Select the `development/project-series` branch.
3. Open `cpp/project 7/project/` and download the repository ZIP using GitHub's Code menu, or clone the repository with Git.
4. If cloning, run `git clone https://github.com/saurabh224s/first-github-practice.git`, then `cd first-github-practice` and `git checkout development/project-series`.
5. Open `cpp/project 7/project` in your terminal.

## C. Configure and build
Run these commands from the project folder:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

On Windows with a Visual Studio generator, the executable is usually `build/Release/hexaview.exe`. On Linux/macOS it is usually `build/hexaview`.

## D. Run it

```bash
./build/hexaview info sample/example.bin
./build/hexaview dump sample/example.bin
./build/hexaview find sample/example.bin "48 45 58 41"
```

On Windows, replace `./build/hexaview` with `./build/Release/hexaview.exe` as appropriate. `info` prints metadata, `dump` displays bytes and printable characters, and `find` reports the first matching offset.

## E. Run automated tests

```bash
ctest --test-dir build --output-on-failure
```

In a multi-configuration Visual Studio build, add `-C Release` if required.

## F. Try your own file
Replace the sample path with a file you own. Start with small files: content-reading commands reject files larger than 64 MiB by design. HexaView never writes to the inspected input.
