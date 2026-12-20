# Guide — Install and Run TaskForge from Zero

## Step 1 — Install prerequisites

- **Windows:** Install Visual Studio 2022 Community and select **Desktop development with C++**. Install CMake 3.20+ and the SQLite development package available for your toolchain (headers and library).
- **macOS:** Install Xcode Command Line Tools with `xcode-select --install`, install CMake, and install SQLite development files if they are not already available.
- **Ubuntu/Debian:** Run `sudo apt update && sudo apt install build-essential cmake libsqlite3-dev`.

Check the tools with `cmake --version` and your compiler's version command.

## Step 2 — Get the repository

1. Open https://github.com/saurabh224s/first-github-practice.
2. Select branch `development/project-series`.
3. Click **Code → Download ZIP**, then extract it. Alternatively, use Git:

```sh
git clone -b development/project-series https://github.com/saurabh224s/first-github-practice.git
cd first-github-practice
```

## Step 3 — Open the project folder

From the repository root, run:

```sh
cd "cpp/project 2/project"
```

## Step 4 — Configure and build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

If CMake cannot find SQLite3, install the SQLite development package and rerun the configure command.

## Step 5 — Run tests

```sh
ctest --test-dir build --output-on-failure -C Release
```

## Step 6 — Add and list tasks

Linux/macOS:

```sh
./build/taskforge tasks.db add "Learn C++ smart pointers"
./build/taskforge tasks.db list
```

Windows with the Visual Studio generator:

```powershell
.\build\Release\taskforge.exe tasks.db add "Learn C++ smart pointers"
.\build\Release\taskforge.exe tasks.db list
```

The `tasks.db` file is created in the current directory and retains tasks between runs.

## Step 7 — Complete or delete a task

Use the ID printed by the add/list command:

```sh
./build/taskforge tasks.db done 1
./build/taskforge tasks.db delete 1
```

On Windows, replace the executable path with `.\build\Release\taskforge.exe`.

## Troubleshooting
- **SQLite not found:** install SQLite development headers and library, then clear/recreate the build folder and configure again.
- **Task not found:** check the numeric ID using `list`.
- **Blank title rejected:** supply at least one non-whitespace character.
- **Database locked:** close other applications currently writing to the same database file.

## Verification status
**Local verification (2026-12-20):** configured and built the Release target with GNU C++ 14.2.0, CMake 3.31.6, and SQLite 3.46.1. CTest reported 1/1 tests passed, including in-memory CRUD checks and a file-backed database reopen test. A CLI smoke test added a task, listed it, marked it complete, and confirmed the completed state on a subsequent list. These checks were run locally; hosted CI has not been configured for this project yet.
