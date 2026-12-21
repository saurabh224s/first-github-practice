# Project summary — FileStamp

FileStamp computes a 64-bit FNV-1a fingerprint and byte count for a file or standard input. It is written in dependency-free C++20 and processes input incrementally in 8 KiB blocks.

## Features
- Binary-safe file and stdin input.
- Fixed-width 16-digit lowercase hexadecimal output.
- Total byte count.
- Reusable stream API separate from the CLI.
- Clear usage, open, and read error handling.
- CMake build and automated tests.

## Scope and limitations
FNV-1a is non-cryptographic. It is not suitable for security, authenticity, password hashing, or adversarial integrity verification. It is not a replacement for SHA-256. The utility does not modify input files.
