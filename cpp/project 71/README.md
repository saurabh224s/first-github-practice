# C++ Project 71 — ByteRunLength

## Summary
ByteRunLength is a dependency-free C++20 run-length encoding (RLE) library for byte sequences. It compresses each maximal group of adjacent equal bytes into a `(value, length)` pair and reconstructs the original bytes from those pairs. It is lossless: decoding a valid encoding produced by `encode` returns the exact original sequence.

## Architecture and working structure
- `include/codec/byte_run_length.hpp`: public `Run` value type and encode/decode API.
- `src/byte_run_length.cpp`: linear encoder and validated decoder.
- `src/main.cpp`: deterministic round-trip demonstration.
- `tests/test_byte_run_length.cpp`: always-active regression checks, including malformed runs and size overflow.
- `CMakeLists.txt`: standalone C++20 build, strict compiler warnings, and CTest integration.

## Beginner-to-advanced explanation
A run is a maximal consecutive group containing the same byte. For example, `4 4 4 9 9 2` becomes `(4,3), (9,2), (2,1)`. The value records which byte to repeat; the length records how many times it appears. The encoder scans once, extending the current run while values match and emitting a pair when the value changes.

The decoder first validates all lengths and computes the total output size with overflow checks. It then reserves the exact capacity and expands each run. A zero-length run is rejected because it contributes no data and can hide malformed input. Adjacent equal runs are accepted during decoding; they are redundant but unambiguous.

RLE is lossless but not guaranteed to reduce size. Inputs with long repeated regions compress well; alternating or random bytes may produce one run per input byte and require more storage. This educational format stores a native `size_t` run length and is not a portable on-disk wire format.

## Complexity
- Encode: O(n) time and O(r) output space, where n is input bytes and r is number of runs; vector growth is proportional to emitted runs rather than preallocating n entries.
- Decode: O(r + n) time and O(n) output space for r runs expanding to n bytes.
- Input: both APIs accept const references and do not modify caller data.

## Build and run — click-by-click
1. Install a C++20 compiler (GCC 10+, Clang 12+, or a current MSVC) and CMake 3.20+.
2. Open a terminal in `cpp/project 71`.
3. Configure a Release build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Compile: `cmake --build build --config Release --parallel`.
5. Run regression tests: `ctest --test-dir build --output-on-failure -C Release`.
6. Run the example: `./build/byte_run_length_demo` (Windows: `build\\Release\\byte_run_length_demo.exe`).

Expected output: `runs=4 round_trip=yes`.

## Tests
The test executable covers empty input, empty decoding, a single byte, one long run, mixed runs, alternating values, byte boundaries 0 and 255, round-trip equality, redundant adjacent runs, zero-length rejection, and decoded-size overflow rejection. Assertions remain active in Release builds.

## Verification record

**Local verification (2026-12-24):**
- GNU C++ 14.2.0 Release build with `-Wall -Wextra -Wpedantic -Werror`.
- CTest: 1/1 regression target passed.
- Regression executable: 13 checks passed.
- Demonstration output verified: `runs=4 round_trip=yes`.

**Hosted verification (2026-12-24):**
- GitHub Actions run #2, run ID `51564326223`, on branch `development/project-series`, head commit `998433759c85b20af7c17dba4c3e027fb8f28003`.
- Job `build-test` concluded `success`.
- Release configuration, strict-warning build, regression tests, demonstration, and job cleanup all completed successfully.
- [Inspect successful GitHub Actions run](https://github.com/saurabh224s/first-github-practice/actions/runs/51564326223).

Project 71 is complete. Project 72 has not been started.

## Scope and limitations
This project operates on in-memory byte vectors. It does not define a stable binary file format, add framing/checksums, stream from files, or promise compression for every input. Allocation failure may still propagate as `std::bad_alloc`.
