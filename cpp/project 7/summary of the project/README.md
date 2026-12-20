# HexaView — Project 7

HexaView is a local-first C++20 command-line utility for understanding binary files without modifying them. It reports file metadata, prints readable hexadecimal/ASCII rows, and searches for byte signatures.

## Commands
- `hexaview info <file>` — file size and extension.
- `hexaview dump <file> [offset] [length]` — hexadecimal bytes with an ASCII gutter.
- `hexaview find <file> <hex-bytes>` — locate the first occurrence of a byte pattern. Separators may be spaces, `:` or `-`.

## Safety and limits
The tool opens files read-only. Operations that load contents are capped at 64 MiB to avoid unexpectedly allocating unbounded memory. The metadata command can inspect larger files. It is an educational inspector, not a forensic acquisition tool, and it does not guarantee secure handling of hostile files or special devices.

## Dependencies
C++20 standard library and CMake 3.20 or newer. No network access or third-party runtime library is needed.
