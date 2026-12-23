# C++ Project 54 — BitStreamKit

BitStreamKit is a dependency-free C++20 library for writing and reading fixed-width unsigned fields in a compact MSB-first bit stream. It demonstrates bit ordering, cross-byte packing, cursor management, range validation, and safe failure semantics.

## Features

- Append fields of 0–64 bits to a byte vector, most-significant bit first.
- Read fields across byte boundaries.
- Reject values that do not fit their requested width.
- Reject reads beyond the declared bit length without changing the cursor or output.
- Track exact bit length so unused padding bits are never read as data.
- Standard-library-only implementation.

## Architecture

```text
caller / demo CLI
       |
       v
   BitWriter ----> byte vector + exact bit count
       |
       | serialized bytes and bit count
       v
   BitReader ----> bounded cursor ----> uint64 fields
```

`BitWriter` appends one bit at a time from the most-significant requested bit to the least-significant. Within each output byte, bit 7 is written first. `BitReader` uses the same convention, so the two operations are inverse for the same field widths.

## Beginner walkthrough

A width of 3 and value 5 means binary `101`. Writing value 3 at width 2 appends `11`, producing the bit sequence `10111`. The first byte becomes `10111101` (`0xBD`); the remaining five bits are padded with three zero bits to form `00101000` (`0x28`). The reader must be given the exact bit count (not the padded byte capacity).

## Advanced notes

- A width of zero is valid and writes/reads no bits.
- A width of 64 is valid; no shift by 64 is performed.
- For widths below 64, the writer rejects values with set bits outside the field.
- A failed read is transactional: both cursor and output argument remain unchanged.
- The format is MSB-first; it is not LEB128 and does not define signed integer encoding.
- The reader stores a non-owning reference: the source byte vector must outlive it and must not be modified while reading.
- Time is O(width) per operation; storage is O(total bits / 8).

## Build and run — click-by-click

### Prerequisites
Install a C++20 compiler (GCC 11+, Clang 14+, or recent MSVC) and CMake 3.20+.

### Linux / macOS
1. Open a terminal.
2. Clone the repository and enter the project directory:
   `git clone https://github.com/saurabh224s/first-github-practice.git`
   `cd first-github-practice/cpp/project\ 54`
3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`
4. Compile: `cmake --build build --parallel`
5. Run tests: `ctest --test-dir build --output-on-failure`
6. Run the demonstration: `./build/bitstream_demo`

### Windows (Visual Studio)
1. Open Developer PowerShell for Visual Studio.
2. Change to `cpp\project 54`.
3. Configure: `cmake -S . -B build`
4. Compile: `cmake --build build --config Release`
5. Test: `ctest --test-dir build -C Release --output-on-failure`
6. Run: `build\Release\bitstream_demo.exe`

The demo writes 3 bits (5), then 2 bits (3), then 8 bits (0xA5). The regression executable checks packing, cross-byte reads, 64-bit fields, invalid widths, storage bounds, and transactional read failure.

## Working structure

- `include/bitstream/bit_stream.hpp`: public writer/reader API.
- `src/bit_stream.cpp`: MSB-first packing and bounded extraction.
- `src/main.cpp`: runnable demonstration.
- `tests/test_bit_stream.cpp`: always-active regression checks.
- `CMakeLists.txt`: library, demo, and CTest targets.

## Scope

This is an educational fixed-width bit-stream primitive. It does not provide file framing, variable-length integers, compression, checksums, or network I/O; those belong in higher-level formats.


## Verification record

GitHub Actions BitStreamKit run #4 (run ID `51308898172`) completed successfully on 2026-12-23. The `build-test` job reported `success`: Release CMake configuration, strict-warning compilation, CTest (1/1 test target passed), and the demonstration all succeeded. The test executable reported 14 checks passed. The demo printed `bits=13 bytes=BD 28`. This is hosted CI evidence; no separate local repository build is claimed in this record. Project 54 is complete; Project 55 has not started.
