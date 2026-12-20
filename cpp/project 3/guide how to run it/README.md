# Click-by-click run guide

## Prerequisites
Install a C++20 compiler and CMake 3.20 or newer. Free options include GCC, Clang, or Visual Studio Community with the C++ desktop workload. No third-party runtime library is required.

## Windows (Visual Studio Developer PowerShell)
1. Open the repository page and select branch `development/project-series`.
2. Click **Code → Download ZIP**, then extract the ZIP.
3. Open **Developer PowerShell for VS** from the Start menu.
4. Change directory into `cpp/project 3/project` using `cd` and the extracted path.
5. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
6. Run `cmake --build build --config Release`.
7. Run `ctest --test-dir build -C Release --output-on-failure`.
8. Create a text file named `sample.log` with one timestamp, severity, and message per line.
9. Run `build\\Release\\loglens.exe sample.log --min WARNING --contains database` (for a single-config generator, the executable may be under `build\\loglens.exe`).

## macOS or Linux
1. Install CMake and a C++20 compiler using your OS package manager or official installer.
2. Download the repository ZIP from GitHub and extract it.
3. Open Terminal and use `cd` to enter `cpp/project 3/project`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Create `sample.log` with records such as `2026-12-20T10:02:00Z ERROR database unavailable`.
8. Run `./build/loglens sample.log --min WARNING --contains database`.

## Command options
- `--min DEBUG|INFO|WARNING|ERROR`: include this severity and more severe entries.
- `--contains TEXT`: include messages containing TEXT, ignoring case.
- Use both options together to narrow results.

## Troubleshooting
- If CMake cannot find a compiler, install the compiler and reopen the terminal so PATH is refreshed.
- If CMake is too old, install a newer release (3.20+).
- If the executable path differs on Windows, inspect the `build` folder; Visual Studio generators commonly add a `Release` subfolder.
- If a line is reported malformed, verify that it contains three fields: timestamp, severity, and message.
