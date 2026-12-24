# C++ Project 68 — ByteFrequency

## Summary
ByteFrequency builds a complete 256-bin histogram for an in-memory sequence of unsigned bytes. Each bin records the number of occurrences of its byte value (0–255). The input is not modified.

## Architecture and working structure
The public `Histogram` type is a fixed-size `std::array<std::size_t, 256>`. The library zero-initializes all bins, scans the input once, and increments the bin indexed by each byte. The demo and regression tests share the library API.

## Beginner-to-advanced explanation
A frequency histogram answers how often each possible byte appears. Because a byte has exactly 256 possible values, a fixed array is simpler and faster than a map: every value has a direct index. The scan is a single pass. The result always contains 256 counters, including zero-count values. `std::size_t` is used for counts so frequencies are not limited to the byte range.

## Complexity
Time O(n) for n input bytes. Auxiliary output storage O(256), which is constant with respect to input length.

## Build and run — click-by-click
1. Install a C++20 compiler and CMake 3.20+.
2. Open a terminal in `cpp/project 68`.
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build --output-on-failure -C Release`.
6. Run: `./build/byte_frequency_demo` (Windows: `build\\Release\\byte_frequency_demo.exe`).

Expected output: `byte 0=1 byte 1=2 byte 2=3 byte 255=1`.

## Scope and limitations
The input is an in-memory vector of bytes. This project does not read files or stream data; it provides the reusable histogram primitive only.

## Verification record

GitHub Actions ByteFrequency run #1 (run ID `51525447470`) completed successfully on 2026-12-24. The `build-test` job conclusion was `success`: checkout, Release CMake configuration, strict-warning compilation, regression tests, demonstration, and job cleanup all passed. The demonstration output was `byte 0=1 byte 1=2 byte 2=3 byte 255=1`. This is hosted CI evidence. The previously recorded local GNU C++ 14.2.0 Release build, CTest 1/1, eight regression checks, and demonstration were independently verified against the matching source/test snapshot; repository checkout was unavailable locally due to network/DNS restrictions.
