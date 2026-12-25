# C++ Project 95 — ByteWindowEntropy

## Summary

ByteWindowEntropy calculates Shannon entropy, in bits per byte, for a half-open window of an indexed byte sequence. It builds on Projects 89 and 94: Project 89 stores sorted positions for each byte, and Project 94 converts those positions into a 256-counter window histogram. This project turns that histogram into a measure of byte-value diversity.

Example:

- Four equally frequent byte values: 2 bits/byte.
- A window containing only one repeated byte: 0 bits/byte.
- Two equally frequent values: 1 bit/byte.

## Architecture and working structure

```text
cpp/project 95/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_window_entropy.hpp
├── src/byte_window_entropy.cpp
├── src/main.cpp
└── tests/test_byte_window_entropy.cpp
```

Data flow:

1. Build or reuse Project 89's `BytePositionIndex`.
2. Ask Project 94 for the 256-value frequency histogram over [begin, end).
3. Sum the counters to obtain the number of selected bytes.
4. For each non-zero counter, compute probability p = count / total.
5. Accumulate -p * log2(p).
6. Return the entropy in bits per byte.

## Beginner explanation

Entropy describes uncertainty or diversity. If every byte is identical, there is no uncertainty about the next byte and entropy is zero. If two values occur equally often, one bit is needed on average to distinguish them. If four values are equally likely, the entropy is two bits.

The project measures the distribution inside a selected range, not the order of bytes. Two windows with the same byte counts have the same entropy even if their bytes are arranged differently.

## Intermediate explanation

The API accepts the reusable `BytePositionIndex` and two offsets. The range is half-open: begin is included and end is excluded. The implementation delegates range counting to Project 94, then computes Shannon entropy from the resulting histogram:

`H = -sum(p * log2(p))`

Zero-frequency values are skipped because their contribution is defined as zero. Empty, reversed, or wholly out-of-range windows return 0.0. An end beyond the indexed input naturally counts all available positions before that boundary.

## Advanced explanation and complexity

Let n be the original input length, and k_v the occurrence count for byte value v.

- Project 89 index build: O(n) time and O(n + 256) storage.
- Project 94 histogram query: O(sum_v log(k_v + 1)), bounded by O(256 log(n + 1)).
- Entropy accumulation: O(256).
- Additional query storage: O(256) for the returned histogram; entropy accumulation itself uses O(1).
- Numerical computation uses double precision and `std::log2`.

The theoretical maximum entropy of a byte-valued source is 8 bits per byte, achieved by a uniform distribution across all 256 values. This statistic measures empirical byte-value diversity; it does not by itself establish cryptographic randomness, compression ratio, or independence between adjacent bytes.

## Build and run — click-by-click

Prerequisites: a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 95" -B build/byte-window-entropy -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-window-entropy --parallel`.
4. Test: `ctest --test-dir build/byte-window-entropy --output-on-failure`.
5. Run: `./build/byte-window-entropy/byte_window_entropy_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown for Linux.
4. Run `./build/byte-window-entropy/byte_window_entropy_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 95" -B build/byte-window-entropy -A x64`.
4. Build: `cmake --build build/byte-window-entropy --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-entropy -C Release --output-on-failure`.
6. Run: `.\build\byte-window-entropy\Release\byte_window_entropy_demo.exe`.

## Regression coverage

The always-active test executable checks uniform four-symbol entropy, constant sequences, balanced binary data, skewed probabilities, empty and reversed windows, out-of-range boundaries, end clamping, empty input, unsigned byte boundaries, non-negativity, and the 8-bit upper bound.

## Verification status

Hosted verification: ByteWindowEntropy GitHub Actions run #2 (ID 51820786302) succeeded on 2026-12-25. Release CMake configuration, strict-warning compilation, CTest regression suite, and demonstration all passed. The initial run caught an incorrect expected entropy for a four-symbol uniform subrange; the expected value was corrected from 1.5 to 2.0 bits and the follow-up run passed. No local run is claimed.

## Status

Project 95 is complete. Project 96 is next and has not started.
