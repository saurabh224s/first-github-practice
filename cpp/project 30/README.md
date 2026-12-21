# RunPack — C++ Project 30
RunPack is a C++20 run-length encoding (RLE) utility for arbitrary binary data. Its format is a sequence of two-byte pairs `[count, value]`, where count is 1–255. Longer runs are split. This educational format is not a general-purpose compression standard; data with few repeats may expand.

## Build and run
Requirements: CMake 3.20+ and a C++20 compiler (GCC, Clang, or MSVC).
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
printf 'aaabcc' | ./build/runpack_cli encode - > sample.rle
./build/runpack_cli decode sample.rle
```
On Windows use `build\\Release\\runpack_cli.exe`. Redirect binary output to files rather than printing it to a terminal.

## Architecture
`include/runpack/rle.hpp` exposes the byte-span API; `src/rle.cpp` implements encoding and decoding; `app/main.cpp` handles binary files/stdin/stdout; `tests/test_rle.cpp` checks round trips and malformed inputs. Encoding is O(n); worst-case encoded output is 2n. Decoding is O(m + output bytes), where m is encoded length.

## Learning path
Beginner: `AAAA` becomes `[4, 'A']`. Intermediate: equal adjacent bytes are grouped, capped at 255 because the count occupies one byte. Advanced: decoding rejects odd-length streams and zero counts. A production format would need framing/versioning and likely checksums. RLE is lossless but not always smaller.

## Limitations
The first CLI buffers complete input. No streaming API, checksum, framing, file-to-file output option, or compression-ratio guarantee. This format is not compatible with PNG, PackBits, or other RLE formats.
