# C++ Project 97 — ByteWindowQuantile

## Summary
Select the byte at a requested zero-based rank after sorting bytes in a half-open input window by unsigned value. Duplicates occupy repeated ranks. For sample input 2A 10 2A FF 10 2A 00 FF 2A and window [2,8), the sorted sequence is 00 10 10 2A FF FF. Rank 0 is 00, rank 3 is 2A, and rank 5 is FF.

## Architecture and working structure
Files: CMakeLists.txt; include/codec/byte_window_quantile.hpp; src/byte_window_quantile.cpp; src/main.cpp; tests/test_byte_window_quantile.cpp.
The implementation reuses Project 89's position index and Project 94's 256-counter range histogram. It visits counters from byte value 0 through 255, subtracting each count from the requested rank until the rank falls inside a bucket.

## Beginner explanation
Imagine sorting every byte in the selected range from smallest to largest. Rank numbering starts at zero. Repeated values remain in the list, so they occupy multiple ranks. A rank outside the list has no answer.

## Intermediate explanation
The API avoids sorting or copying the input window. It obtains the fixed 256-value histogram, then walks buckets in unsigned byte order. If remaining rank is smaller than the current bucket count, that byte is the answer. Otherwise the count is subtracted and the scan continues. Empty/reversed windows and unavailable ranks return std::nullopt. An end beyond the input includes available bytes; a start beyond the input yields no result.

## Advanced explanation
Let n be input length and k_v the occurrence count of byte v. Building the Project 89 index costs O(n) time and O(n+256) storage. Project 94's histogram costs at most O(256 log(n+1)). Selection scans at most 256 counters, O(256) time, with O(1) additional query storage. Correctness follows from the invariant that remaining is the target rank after all smaller byte values have been removed. When remaining is less than a bucket count, the target lies in that bucket.

## API
std::optional<std::uint8_t> byte_quantile_in_window(const BytePositionIndex&, std::size_t begin, std::size_t end, std::size_t rank).

## Build and run — click-by-click
Prerequisites: C++20 compiler and CMake 3.20+. GCC, Clang, CMake and Visual Studio Community are free tools.

### Linux
1. Open a terminal at repository root.
2. Configure: cmake -S "cpp/project 97" -B build/byte-window-quantile -DCMAKE_BUILD_TYPE=Release
3. Build: cmake --build build/byte-window-quantile --parallel
4. Test: ctest --test-dir build/byte-window-quantile --output-on-failure
5. Run: ./build/byte-window-quantile/byte_window_quantile_demo

### macOS
1. Install Xcode Command Line Tools and CMake.
2. Open Terminal at repository root.
3. Run the Linux configure, build and CTest commands.
4. Run ./build/byte-window-quantile/byte_window_quantile_demo.

### Windows / Visual Studio
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell at repository root.
3. Configure: cmake -S "cpp/project 97" -B build/byte-window-quantile -A x64
4. Build: cmake --build build/byte-window-quantile --config Release --parallel
5. Test: ctest --test-dir build/byte-window-quantile -C Release --output-on-failure
6. Run: .\build\byte-window-quantile\Release\byte_window_quantile_demo.exe

## Regression coverage
21 always-active assertions cover first/middle/last ranks, duplicates, rank equal to or beyond size, full/prefix/singleton windows, empty/reversed/out-of-range windows, end clamping, unsigned ordering including 0x80 and 0xFF, and empty input.

## Verification status
The dedicated GitHub Actions workflow verified Release configuration, strict-warning compilation, CTest 1/1, and the demonstration. Run #4 (ID 51836319998) succeeded on 2026-12-25 after the first run exposed an incorrect expected value for rank 2; the regression expectation was corrected in commit 257df04d. The hosted regression executable reported 21 checks passed. No separate local test run is claimed.

## Status
Project 97 is complete. Source, documentation, regression tests, and hosted verification are complete. Project 98 is next.
