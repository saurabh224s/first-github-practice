# JsonScope — Project Summary

JsonScope is a dependency-free C++20 command-line JSON syntax validator. It reads one JSON file and reports whether its contents follow JSON grammar. Invalid input produces a byte offset and concise reason.

## Features
- Objects, arrays, strings, numbers, booleans and null.
- JSON whitespace and standard string escapes, including four-hex-digit `\\u` escapes.
- Strict number grammar (no leading zeroes; fraction/exponent digits required).
- Rejection of trailing content, malformed separators and unescaped control bytes.
- Maximum nesting depth of 256 to bound recursive parser depth.
- Exit code 0 for valid JSON, 1 for invalid JSON, and 2 for usage/file errors.

## Scope and limitations
This is a syntax validator, not a schema validator, formatter, or data extractor. It does not decode Unicode escape sequences or validate UTF-8 byte sequences; it checks JSON escape syntax. Duplicate object keys are syntactically accepted. Input is read into memory, so memory use is proportional to file size.

## Dependencies
C++20 compiler and CMake 3.20 or newer. No third-party runtime libraries.
