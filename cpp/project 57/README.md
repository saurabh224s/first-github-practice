# C++ Project 57 — RingBufferKit

RingBufferKit is a fixed-capacity FIFO byte queue implemented as a circular buffer. It uses only C++20 and the standard library.

## Features
- O(1) push and pop.
- Fixed storage; no allocation after construction.
- Explicit full/empty behavior: failed operations return false.
- FIFO order across wrap-around.
- Clear without reallocating.

## Architecture
The vector stores bytes. `head_` identifies the next byte to remove, `tail_` the next slot to fill, and `size_` distinguishes empty from full. Both indices advance modulo capacity. Invariant: 0 <= size <= capacity.

## Beginner example
A capacity-three queue accepts 1, 2, 3. A fourth push fails. Pop returns 1; pushing 4 then succeeds in the freed slot. Further pops return 2, 3, 4.

## Complexity and advanced notes
Push and pop are O(1); storage is O(capacity). This implementation is single-threaded and not lock-free. It stores bytes, not arbitrary objects. Capacity zero is rejected. Failed pop leaves the output argument unchanged.

## Working structure
- `include/ringbuffer/ring_buffer.hpp`: public API.
- `src/ring_buffer.cpp`: circular indexing and state.
- `src/main.cpp`: demonstration.
- `tests/test_ring_buffer.cpp`: always-active regression checks.
- `CMakeLists.txt`: build and CTest.

## Click-by-click run guide
### Linux/macOS
1. Install a C++20 compiler and CMake 3.20+.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 57`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/ringbuffer_demo`.

### Windows
1. Install Visual Studio 2022 with the C++ workload and CMake.
2. Open Developer PowerShell in `cpp\project 57`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\ringbuffer_demo.exe`.

## Verification record
The exact committed header, implementation, demo, tests, and CMake configuration were fetched from `development/project-series` and reproduced in a clean temporary directory. GNU C++ 14.2.0 Release configuration and strict-warning compilation (`-Wall -Wextra -Wpedantic -Werror`) succeeded; CTest passed 1/1, and the regression executable completed successfully. The demo printed `FIFO: 10 20 30` and `size=0 capacity=4`. This is an independent local build of the fetched source. Hosted verification: GitHub Actions run #1 (run ID `51393166209`) completed successfully on 2026-12-23. The `build-test` job's checkout, Release configuration, strict-warning build, regression-test, and demonstration steps all completed with success. This confirms hosted CI for the committed RingBufferKit workflow.
