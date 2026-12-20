# ByteSketch — C++ Project 21

ByteSketch is a dependency-free C++20 command-line utility that analyzes a file or standard input as raw bytes. It reports total bytes, printable ASCII bytes, ASCII whitespace, zero bytes, and Shannon entropy in bits per byte.

## Features
- Binary-safe streaming input; embedded null bytes are counted correctly.
- A 256-entry frequency histogram for all byte values.
- Shannon entropy calculation; empty input has entropy zero.
- File input and standard-input mode using a single hyphen argument.
- Clear usage, open, and read-error exit statuses.

## Scope
Printable and whitespace classifications are ASCII-only. Entropy is descriptive, not proof of encryption or compression quality. The program does not modify files, infer text encodings, or recursively scan directories.
