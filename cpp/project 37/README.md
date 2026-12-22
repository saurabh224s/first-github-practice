# C++ Project 37 — Adler32Kit

Adler32Kit is a dependency-free C++20 implementation of the Adler-32 checksum used by the zlib data format. It provides a reusable binary-safe library, incremental update support, and a command-line tool that prints an eight-digit uppercase hexadecimal checksum.

## Quick start
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/adler32kit Wikipedia
# 11E60398
```
Windows multi-configuration generators: use cmake --build build --config Release and run build\Release\adler32kit.exe Wikipedia.

## Features
- Adler-32 with modulus 65521 and initial state 1.
- Binary-safe std::span<const std::byte> library interface.
- Incremental checksum updates for chunked input.
- Eight-digit uppercase hexadecimal CLI output.
- C++20, CMake 3.20+, CTest, no third-party dependencies.

## Architecture
- include/adler32kit/adler32.hpp: public one-shot and incremental API.
- src/adler32.cpp: two-sum checksum implementation.
- src/main.cpp: argument validation and output formatting.
- tests/test_adler32.cpp: always-active known-vector and behavior checks.
- sample.txt: RFC 1950 example input.

## Beginner-to-advanced explanation
**Beginner:** Adler-32 creates a 32-bit value that can help detect accidental changes in data. It is a checksum, not encryption, and must not be used for security or authentication.

**Intermediate:** The checksum contains two 16-bit sums. Start with s1=1 and s2=0. For each byte b, update s1=(s1+b) mod 65521, then s2=(s2+s1) mod 65521. The final value is (s2 shifted left 16 bits) OR s1.

**Advanced:** The prime modulus 65521 keeps each component within 16 bits. The incremental API accepts a previous packed state, so a stream can be processed in chunks without retaining the full message. Runtime is O(n), auxiliary space O(1). Optimized implementations can safely defer reductions over bounded blocks.

## Click-by-click run guide
### Linux / macOS
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and switch to development/project-series.
3. Open a terminal in cpp/project 37.
4. Configure with cmake -S . -B build -DCMAKE_BUILD_TYPE=Release.
5. Compile with cmake --build build --parallel.
6. Test with ctest --test-dir build --output-on-failure.
7. Run ./build/adler32kit Wikipedia.
8. Confirm output 11E60398.

### Windows
1. Install Visual Studio 2022 with Desktop development with C++ and CMake.
2. Open PowerShell in cpp\project 37.
3. Configure with cmake -S . -B build.
4. Compile with cmake --build build --config Release.
5. Test with ctest --test-dir build -C Release --output-on-failure.
6. Run build\Release\adler32kit.exe Wikipedia.
7. Confirm 11E60398.

## Scope and limitations
The CLI accepts one text argument; the library supports arbitrary binary bytes. The checksum detects many accidental errors but is not cryptographically secure. File streaming and zlib container parsing are outside scope.

## Reference
Adler-32 parameters and its role in the zlib format are specified in RFC 1950, sections 2.2 and 8.2: https://datatracker.ietf.org/doc/html/rfc1950


## Verification record

Verified locally with GNU C++ 14.2.0 in Release mode: CMake configuration and strict-warning compilation succeeded; CTest passed 1/1. CLI checks returned Wikipedia → 11E60398, 123456789 → 091E01DE, hello → 062C0215, and missing arguments returned exit code 2 with usage text.

GitHub Actions Adler32Kit run #1 (run ID 50999870140, workflow commit 8181cf2155a44ebb84a2822ecb824647d529a759) completed successfully on 2026-12-22. The build-test job conclusion was success: Release configuration, strict-warning build, CTest, and both known-vector CLI checks all passed. This hosted run verified the project source and tests.