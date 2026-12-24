# C++ Project 69 — ByteEntropy

## Summary
ByteEntropy calculates Shannon entropy for an in-memory sequence of bytes and reports the result in bits per byte. It is a compact measure of the distribution's uncertainty; it is not a compression-ratio predictor or a cryptographic security test.

## Architecture and working structure
- `include/stats/byte_entropy.hpp`: small reusable public API.
- `src/byte_entropy.cpp`: counts all 256 byte values, then sums their Shannon contributions.
- `src/main.cpp`: deterministic demonstration.
- `tests/test_byte_entropy.cpp`: always-active regression checks.
- `CMakeLists.txt`: dependency-free C++20 build and CTest integration.

The algorithm first builds a fixed 256-entry frequency table. It then converts each non-zero frequency into a probability and accumulates `-p * log2(p)`. Zero-frequency bins are skipped, avoiding `log2(0)`.

## Beginner-to-advanced explanation
A byte has 256 possible values. If every input byte is identical, observing the next byte is fully predictable and entropy is zero. If two byte values occur equally often, the entropy is one bit per byte. If all 256 values occur equally often, the entropy is eight bits per byte.

For probabilities p(i), Shannon entropy is:

`H = -sum(p(i) * log2(p(i)))`

The implementation uses a histogram rather than comparing every pair of bytes. It accepts unsigned bytes, so values 128–255 index the table safely. Empty input returns 0.0 by convention. Floating-point results should be compared with a tolerance in tests.

## Complexity
- Time: O(n + 256), effectively O(n), for n input bytes.
- Auxiliary storage: O(256), constant with respect to input length.
- Input: unchanged.

## Build and run — click-by-click
1. Install a C++20 compiler (GCC 10+, Clang 12+, or a recent MSVC) and CMake 3.20+.
2. Open a terminal in `cpp/project 69`.
3. Configure a Release build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Compile: `cmake --build build --config Release --parallel`.
5. Run tests: `ctest --test-dir build --output-on-failure -C Release`.
6. Run the demo: `./build/byte_entropy_demo` (Windows: `build\Release\byte_entropy_demo.exe`).

Expected demo output: `entropy=1.0 bits/byte`.

## Verification record
GitHub Actions run #1 (`51534374001`) completed successfully on 2026-12-24. The `build-test` job reported success for checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion. The matching source snapshot was also independently compiled with GNU C++20 strict warnings; all eight regression checks passed and the demonstration output was verified locally.

## Scope and limitations
This project operates on an in-memory vector. It does not read files, stream large inputs, estimate compression output, or establish whether data is cryptographically random. Entropy depends on the observed byte distribution and can miss patterns in byte ordering.
