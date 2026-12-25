# C++ Project 96 — ByteWindowMode

## Summary

ByteWindowMode finds the most frequent byte value or values in a half-open window of an indexed byte sequence. It returns every tied mode in ascending unsigned-byte order and reports the shared maximum frequency.

Example for input `2A 10 2A FF 10 2A 00 FF 2A` and window `[2,8)`:

- The selected bytes are `2A FF 10 2A 00 FF`.
- `2A` and `FF` each occur twice.
- Result: modes `[0x2A, 0xFF]`, frequency `2`.

## Architecture and working structure

```text
cpp/project 96/
├── CMakeLists.txt
├── README.md
├── include/codec/byte_window_mode.hpp
├── src/byte_window_mode.cpp
├── src/main.cpp
└── tests/test_byte_window_mode.cpp
```

Data flow:

1. Build or reuse Project 89's `BytePositionIndex`.
2. Ask Project 94's `byte_frequency_in_window` for the 256-value histogram of `[begin,end)`.
3. Scan the fixed histogram once.
4. When a larger count is found, replace the current mode list.
5. When a non-zero count ties the maximum, append that byte value.
6. Return all modes and their shared frequency.

## Beginner explanation

The mode is the value that appears most often. A dataset can have more than one mode: if two or more values share the highest count, all of them are modes. For example, `A B A B C` has two modes, A and B, each appearing twice.

This project applies that idea to bytes in a selected part of an input. The range is half-open: the first position is included and the end position is excluded.

## Intermediate explanation

The API accepts a reusable `BytePositionIndex` and two offsets. Project 94 finds the frequency of each possible byte using the sorted occurrence positions. ByteWindowMode then scans exactly 256 counters. It keeps the complete tie set rather than silently selecting an arbitrary winner.

An empty or reversed window, or a window wholly beyond the input, produces an empty value list and frequency zero. If end exceeds the input length, available positions before that boundary are counted. Values are returned in ascending unsigned-byte order because the histogram is scanned from 0 through 255.

## Advanced explanation and complexity

Let n be the indexed input length and k_v the number of occurrences of byte v.

- Building Project 89's index: O(n) time and O(n + 256) storage.
- Project 94's window histogram: O(sum_v log(k_v + 1)), bounded by O(256 log(n + 1)).
- Mode selection: O(256).
- Output storage: O(d), where d is the number of tied modes and d <= 256.
- No additional scan of the original input is required.

The API returns a value object containing a vector of tied byte values and a shared frequency. The vector owns its data, so it remains valid independently of the index. Byte comparisons use `std::uint8_t`, avoiding signed-char ordering ambiguity.

## API

```cpp
struct ByteWindowMode {
    std::vector<std::uint8_t> values;
    std::size_t frequency{0};
};

[[nodiscard]] ByteWindowMode byte_mode_in_window(
    const BytePositionIndex& index,
    std::size_t begin,
    std::size_t end);
```

## Build and run — click-by-click

Prerequisites: a C++20 compiler and CMake 3.20 or newer. GCC, Clang, CMake, and Visual Studio Community are free tools.

### Linux

1. Open a terminal at the repository root.
2. Configure: `cmake -S "cpp/project 96" -B build/byte-window-mode -DCMAKE_BUILD_TYPE=Release`.
3. Build: `cmake --build build/byte-window-mode --parallel`.
4. Test: `ctest --test-dir build/byte-window-mode --output-on-failure`.
5. Run: `./build/byte-window-mode/byte_window_mode_demo`.

### macOS

1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at the repository root.
3. Run the same configure, build, and CTest commands shown for Linux.
4. Run `./build/byte-window-mode/byte_window_mode_demo`.

### Windows with Visual Studio

1. Install Visual Studio 2022 with the Desktop development with C++ workload and CMake.
2. Open PowerShell at the repository root.
3. Configure: `cmake -S "cpp/project 96" -B build/byte-window-mode -A x64`.
4. Build: `cmake --build build/byte-window-mode --config Release --parallel`.
5. Test: `ctest --test-dir build/byte-window-mode -C Release --output-on-failure`.
6. Run: `.\\build\\byte-window-mode\\Release\\byte_window_mode_demo.exe`.

## Regression coverage

The always-active test executable checks: a two-way tie in a window, a unique mode, singleton windows, tied singleton values, empty and reversed windows, wholly out-of-range windows, end clamping, unsigned byte ordering including 0x80 and 0xFF, constant input, empty input, and a three-way tie.

## Verification status

Project 96 has been committed with its reusable API, implementation, demo, CMake build, 24 always-active regression assertions, architecture, learning material, run guide, and dedicated GitHub Actions workflow. Hosted GitHub Actions run #2 (ID 51828371636) succeeded on 2026-12-25: checkout, Release configuration, strict-warning compilation, CTest 1/1, and the demonstration all passed. The demo printed `window=[2,8) max_frequency=2 modes=0x2A,0xFF`. No separate local build or test run is claimed.

## Status

Project 96 is active. Project 97 must not start until source, documentation, and available tests are complete and verified.
