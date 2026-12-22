# C++ Project 35 — ByteOrder

ByteOrder is a dependency-free C++20 utility for encoding unsigned 64-bit integers into eight bytes and decoding byte sequences using big-endian or little-endian order.

## Quick start

```sh
./build/byteorder encode 72623859790382856 be
# 0102030405060708

./build/byteorder decode 0807060504030201 le
# 72623859790382856
```

## Features

- Big-endian and little-endian conversion.
- Fixed-width eight-byte encoding for every `uint64_t`.
- Decoding of one through eight bytes.
- Strict decimal and hexadecimal CLI parsing.
- Transactional decode: output remains unchanged on invalid input.
- Reusable C++20 library, CLI, CMake build, and regression tests.
- No third-party dependencies.

## Architecture and working structure

1. The CLI validates the operation and byte-order selector (`be` or `le`).
2. Encode parses a complete unsigned decimal token with `std::from_chars`.
3. The library extracts eight bytes using shifts and masks.
4. Decode parses pairs of hexadecimal digits into bytes.
5. The library accumulates the bytes in the selected order and publishes the value only after validation.
6. The CLI prints a decimal value or a fixed-width hexadecimal byte sequence.

Encoding and decoding are O(n) in byte count; for this fixed-width API, n is at most eight. Auxiliary storage is bounded.

## Endianness explained

Big-endian stores the most significant byte first. Little-endian stores the least significant byte first. For the value `0x0102030405060708`, the byte sequences are:

- Big-endian: `01 02 03 04 05 06 07 08`
- Little-endian: `08 07 06 05 04 03 02 01`

Endianness describes byte order in a multi-byte value; it does not change the numeric value.

## Beginner-to-advanced explanation

At beginner level, think of a 64-bit integer as eight boxes, each holding one byte. Endianness decides which box is written first. The `be` mode writes the most significant byte first; `le` writes the least significant byte first.

At intermediate level, encoding uses right shifts and a mask (`0xff`) to extract each byte. Decoding shifts the accumulated value by eight bits before adding the next byte for big-endian input. Little-endian decoding places each byte at its corresponding eight-bit offset.

At advanced level, the implementation performs explicit byte arithmetic rather than reinterpreting an integer's in-memory representation. This makes the result independent of the host machine's native endianness and avoids alignment and aliasing problems. The library accepts one to eight bytes when decoding, treating the supplied sequence as an unsigned value. Failed decoding leaves the caller's output unchanged.

## Build and test

Requirements: C++20 compiler and CMake 3.20+.

### Linux / macOS

1. Install Git, CMake, and a C++20 compiler using your package manager.
2. Clone the repository.
3. In a terminal, change directory to `cpp/project 35`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run the two examples above.

### Windows (Visual Studio)

1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open PowerShell in `cpp/project 35`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release --parallel`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\byteorder.exe encode 72623859790382856 be`.

## Automated tests

The CTest executable uses always-active checks for big/little encoding and decoding, short inputs, zero, UINT64_MAX, empty-input rejection, oversized-input rejection, and transactional output behavior.

## Scope and limitations

This project handles unsigned integers only. It does not inspect native memory, signed integer representations, floating-point values, arbitrary-width integers, or network protocols. The CLI accepts decimal integers and hexadecimal byte strings without separators.

## Verification record

GitHub Actions ByteOrder run #2 (run ID `50971869780`) completed successfully on 2026-12-22. The `build-test` job concluded `success`: Release CMake configuration, strict-warning compilation, CTest, big-endian CLI verification, little-endian CLI verification, and malformed-hexadecimal rejection all passed. The workflow job record reports success for each substantive step. This is hosted CI evidence; no separate local execution is claimed in this record. Project 35 is complete.
