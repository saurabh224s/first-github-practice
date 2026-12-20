# TextFlow — C++ Project 15

TextFlow is a local-first C++20 command-line text reflow utility. It reads a text file or standard input, normalizes runs of whitespace between words, and emits lines no wider than a user-selected column width. Blank input lines separate paragraphs. A token longer than the requested width is split into width-sized chunks.

## Features
- Configurable width from 1 through 100000.
- File input or standard input (`-`).
- Blank-line paragraph separation.
- Whitespace normalization.
- Deterministic splitting of overlong tokens.
- Reusable stream-based C++ API.
- Clear usage, width, and file errors.

## Dependencies and limitations
Requires a C++20 compiler and CMake 3.20 or newer. It uses only the standard library. Width is measured in bytes, not terminal display columns, so multi-byte UTF-8 and wide East Asian characters may not align visually. TextFlow is not a Markdown-aware formatter.
