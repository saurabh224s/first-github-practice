# FileStamp — C++ Project 29

FileStamp is a local-first C++20 command-line utility that calculates a 64-bit FNV-1a fingerprint and byte count for a file or standard input. It reads binary data in fixed 8 KiB chunks, so memory use does not grow with file size.

> **Important:** FNV-1a is a non-cryptographic checksum. Do not use it for password storage, authenticity, signatures, or security-sensitive integrity checks. Collisions are possible.

## Build and run

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/filestamp sample/example.txt
printf 'hello' | ./build/filestamp -
```

Output includes a fixed-width lowercase hexadecimal fingerprint, byte count, and source name. Exit code 2 indicates usage/open errors; exit code 1 indicates a read/runtime failure.
