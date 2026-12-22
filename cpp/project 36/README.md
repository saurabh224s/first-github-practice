# C++ Project 36 — CRC32Kit

CRC32Kit is a dependency-free C++20 implementation of the standard CRC-32/ISO-HDLC checksum. It exposes a reusable library function and a small command-line program that prints an eight-digit uppercase hexadecimal checksum for a text argument.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/crc32kit 123456789
# CBF43926
```

On Windows with a multi-configuration generator, build with `cmake --build build --config Release` and run `build\Release\crc32kit.exe 123456789`.

## Features

- CRC-32/ISO-HDLC (reflected polynomial `0xEDB88320`, initial/final XOR `0xFFFFFFFF`).
- Binary-safe library API accepting a byte span.
- Deterministic eight-character uppercase hexadecimal CLI output.
- C++20, CMake, CTest, and no third-party dependencies.

## Architecture and working structure

- `include/crc32kit/crc32.hpp`: public function declaration.
- `src/crc32.cpp`: bitwise CRC-32 implementation.
- `src/main.cpp`: argument validation and hexadecimal presentation.
- `tests/test_crc32.cpp`: always-active regression checks.
- `sample.txt`: canonical known-vector input.

The library initializes the register to all ones. For each byte it XORs the byte into the low register bits, then performs eight reflected polynomial steps. The final register is XORed with all ones. The implementation uses a branch-free mask for each bit step.

## Beginner-to-advanced explanation

**Beginner:** CRC is a compact checksum used to detect accidental changes to data. It is not encryption and does not authenticate a message. The same bytes always produce the same checksum.

**Intermediate:** CRC-32 processes each input byte and updates a 32-bit register. The reflected polynomial used by the common CRC-32/ISO-HDLC variant is `0xEDB88320`. The standard initialization and final XOR are both `0xFFFFFFFF`.

**Advanced:** For each bit, `mask = 0 - (crc & 1)` produces either all zeroes or all ones. XORing the polynomial masked by this value implements the conditional polynomial reduction without a branch. The current implementation is a straightforward O(8n) bitwise reference implementation, with O(1) auxiliary space. Table-driven or hardware-accelerated variants could be added later while preserving the API and test vectors.

## Click-by-click run guide

### Linux / macOS

1. Install a C++20 compiler, CMake 3.20+, and Git using your package manager.
2. Clone this repository and switch to `development/project-series`.
3. Open a terminal in `cpp/project 36`.
4. Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Run `cmake --build build --parallel`.
6. Run `ctest --test-dir build --output-on-failure`.
7. Run `./build/crc32kit 123456789`; expected checksum: `CBF43926`.

### Windows

1. Install Visual Studio with the Desktop development with C++ workload and CMake.
2. Open PowerShell in `cpp/project 36`.
3. Run `cmake -S . -B build`.
4. Run `cmake --build build --config Release --parallel`.
5. Run `ctest --test-dir build -C Release --output-on-failure`.
6. Run `build\Release\crc32kit.exe 123456789`; expected checksum: `CBF43926`.

## Tests

The regression executable checks two standard known vectors (`123456789` → `0xCBF43926` and `hello` → `0x3610A686`), empty input, and a binary byte sequence containing NUL/high-bit values.

## Scope and limitations

The CLI accepts one text argument; shell quoting is needed for spaces. The library itself accepts arbitrary bytes. CRC-32 is designed for accidental-error detection, not cryptographic security, collision resistance, or tamper protection. The implementation is a simple bitwise reference version, not optimized for high-throughput workloads.

## Verification status

Source, CMake, tests, sample, and this guide are committed. In this session, the fetched library and current four-check test source were compiled with GNU C++20 using `-Wall -Wextra -Wpedantic -Werror`; all four checks passed. The CLI was compiled with the same strict flags and the `123456789` smoke check returned `CBF43926`. GitHub Actions run #2 (run ID `50989529862`, after the second known-vector regression was committed) completed successfully. The `build-test` job reported success for Release configuration, strict-warning build, CTest, and CLI known-vector check. The source, current four regression checks, and CLI are therefore verified locally; the latest regression revision is also verified by hosted CI. Project 36 is complete.
