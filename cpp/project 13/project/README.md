# LineScout — C++ Project 13

A C++20 streaming literal text search utility. It searches a named file or standard input, prints matching lines with 1-based line numbers, and supports optional ASCII case-insensitive matching.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run from this directory:

```sh
./build/linescout sample.txt error
cat sample.txt | ./build/linescout - error --ignore-case
```

Exit codes: 0 means at least one match, 1 means no matches, and 2 means invalid arguments or an input error. An empty query matches every input line.

## Current completion status

The initial implementation, documentation, and expanded automated edge-case tests are committed. The case-insensitive comparison was made explicitly ASCII-only and locale-independent. The available tests have **not yet been executed in this run**; do not mark this project complete until a clean local or hosted CMake build, CTest run, and CLI smoke checks succeed.
