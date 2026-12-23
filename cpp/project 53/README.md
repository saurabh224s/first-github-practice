# C++ Project 53 — VarIntKit

VarIntKit encodes and decodes unsigned 64-bit integers using unsigned LEB128 (base-128 variable-length integers). It is dependency-free C++20 and provides a reusable library plus a command-line tool.

## Examples

    ./build/varintkit encode 300
    # AC 02
    ./build/varintkit decode AC02
    # 300

Each byte contributes seven payload bits. The high bit indicates whether another byte follows. Values use one to ten bytes.

## Architecture and working structure

- include/varint/varint.hpp: public encode/decode API.
- src/varint.cpp: bounded LEB128 implementation.
- src/main.cpp: strict decimal and hexadecimal CLI parsing.
- tests/test_varint.cpp: always-active regression checks.
- CMakeLists.txt: library, CLI, and CTest targets.

Encoding repeatedly emits the low seven bits and shifts the value right by seven. Decoding accumulates seven-bit groups. The tenth byte is restricted to 0 or 1 so values cannot overflow uint64. Decoding requires exactly one complete value and leaves the caller's output unchanged on failure.

## Beginner to advanced

A byte stores seven data bits plus one continuation flag. For 300, the encoded bytes are 0xAC 0x02: the first byte carries seven payload bits and sets its continuation bit; the second byte terminates the value.

The encoder performs O(k) work and uses O(k) output space, where k is at most 10. The decoder performs O(k) time and O(1) auxiliary space. It rejects empty input, unterminated sequences, more than ten bytes, invalid tenth-byte payload/continuation, and trailing bytes and non-canonical overlong encodings. This API decodes one complete uint64 value, not a concatenated stream.

## Build and run — click by click

1. Install a C++20 compiler and CMake 3.20 or newer.
2. Open a terminal in cpp/project 53.
3. Configure: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
4. Build: cmake --build build --config Release.
5. Test: ctest --test-dir build --output-on-failure.
6. Encode: ./build/varintkit encode 300 (expected AC 02).
7. Decode: ./build/varintkit decode AC02 (expected 300).
8. Windows: use build/Release/varintkit.exe with the same arguments.

## Scope and limitations

This is unsigned LEB128, not Protocol Buffers ZigZag signed encoding. The CLI uses whitespace-free hexadecimal byte pairs for decoding. It does not read or write binary files.

## Verification

GitHub Actions VarIntKit run #3 (run ID `51285087973`, checked 2026-12-23) completed successfully. The `build-test` job concluded `success`: Release CMake configuration, strict-warning compilation, CTest regression suite, CLI encode/decode checks (`300` ↔ `AC 02`), and malformed/non-canonical input rejection all passed. The 13 regression scenarios ran in the hosted build. This is hosted CI evidence; no separate local execution is claimed.
