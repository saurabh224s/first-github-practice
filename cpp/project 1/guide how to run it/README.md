# Guide: Set Up and Run PulseSearch from Zero

## Step 1 — Install the tools

- **Windows:** Install Visual Studio 2022 Community. In the installer, select the **Desktop development with C++** workload. Install CMake 3.20 or newer if it is not already available.
- **macOS:** Open Terminal and run `xcode-select --install`. Install CMake 3.20 or newer using the package manager you prefer.
- **Ubuntu/Debian:** Open Terminal and run `sudo apt update && sudo apt install build-essential cmake`.

Open a new terminal after installation. Run `cmake --version` and `g++ --version` (or `clang++ --version` on macOS) to check the tools.

## Step 2 — Download the project

1. Open the repository page: https://github.com/saurabh224s/first-github-practice
2. Use the branch selector and choose `development/project-series`.
3. Click the green **Code** button, then **Download ZIP**. Extract the ZIP to a folder you can find easily.
4. Alternatively, if Git is installed, open a terminal and run:

```sh
git clone -b development/project-series https://github.com/saurabh224s/first-github-practice.git
cd first-github-practice
```

5. Open a terminal in the repository folder, then move into `cpp/project 1/project`:

```sh
cd "cpp/project 1/project"
```

## Step 3 — Configure the build

Run this command from the project folder:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

CMake creates the build files in a new `build` folder. If CMake reports that no compiler is available, install the compiler workload/toolchain from Step 1 and reopen the terminal.

## Step 4 — Compile the application and tests

```sh
cmake --build build --config Release
```

Wait for the command to finish. The executable and test executable are created inside the build folder.

## Step 5 — Run the automated tests

```sh
ctest --test-dir build --output-on-failure -C Release
```

A successful run reports that all tests passed. The test checks recursive discovery, supported file extensions, case-insensitive searching, ranking, preview truncation, empty/punctuation-only queries, missing terms, result limits, replacement of an existing index, and clearing the index after a failed directory scan. A GitHub Actions workflow also runs the build and CTest suite on Ubuntu, macOS, and Windows for branch pushes and pull requests.

## Step 6 — Make a small searchable folder

Create a folder named `sample-notes` inside the `project` folder (or use any folder path you prefer). Inside it, create `cpp.txt` with:

```text
C++ systems programming uses memory management and fast algorithms.
```

Create another file named `python.md` with:

```text
Python supports data science and machine learning.
```

Only `.txt` and `.md` files are indexed.

## Step 7 — Search your notes

Run from the project folder, replacing the sample folder path if you created it elsewhere.

**Linux/macOS:**

```sh
./build/pulsesearch ./sample-notes "memory management"
```

**Windows PowerShell (Visual Studio generator):**

```powershell
.\build\Release\pulsesearch.exe .\sample-notes "memory management"
```

PulseSearch prints the number of indexed documents, ranked matching file paths, BM25 scores, and a short preview. Search is local; file contents are not uploaded.

## Troubleshooting

- **CMake not found:** Install CMake, close and reopen the terminal, then retry.
- **Compiler not found:** Install the C++ toolchain or use the Visual Studio Developer Command Prompt.
- **No documents found:** Check that the folder exists and contains readable `.txt` or `.md` files.
- **No results:** Search for a word that appears in your notes.
- **Build errors:** Check that your compiler supports C++20 and CMake is version 3.20 or newer.

## Verification record

The project was configured and built in Release mode with GNU C++ 14.2.0 and CMake in the development environment. CTest reported **1/1 tests passed**, and a sample CLI search returned the expected C++ note. Repeat the commands above on your own machine to verify your local toolchain.

## Completion checklist

- [ ] Compiler and CMake installed
- [ ] Configure succeeds
- [ ] Build succeeds
- [ ] CTest passes
- [ ] Search returns expected documents
