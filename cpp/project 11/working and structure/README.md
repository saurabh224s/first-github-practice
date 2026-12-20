# Architecture and working structure

## Components
- `include/bytecount/count.hpp`: reusable `Counts` structure and streaming `count_stream(std::istream&)` algorithm.
- `src/main.cpp`: argument validation, binary file opening, stdin selection, output and error handling.
- `tests/test.cpp`: deterministic regression checks.
- `CMakeLists.txt`: C++20 targets, strict GNU/Clang warnings, and CTest registration.

## Data flow
1. Validate that exactly one argument was supplied.
2. Select stdin for `-`, otherwise open the named file in binary mode.
3. Read one byte at a time; update byte and newline counters.
4. Maintain a one-bit `in_word` state to count transitions from whitespace to non-whitespace.
5. Check stream I/O state and print the three totals.

## Complexity
Time is O(n) for n input bytes. Auxiliary memory is O(1), independent of file size. The implementation uses fixed-size state and does not buffer the complete file itself.
