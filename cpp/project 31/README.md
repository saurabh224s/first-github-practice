# Base64Kit

Base64Kit is a small, dependency-free C++20 Base64 encoder/decoder for files and standard input. It implements the standard RFC 4648 alphabet and `=` padding. The library is binary-safe; the CLI writes decoded bytes without text conversion.

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Use

```sh
printf 'hello' | ./build/base64kit_cli encode -
# aGVsbG8=
printf 'aGVsbG8=' | ./build/base64kit_cli decode -
# hello
./build/base64kit_cli encode sample/input.txt
./build/base64kit_cli decode encoded.txt > restored.bin
```

Use `-` for standard input. Decode rejects malformed lengths, alphabet characters, padding placement, and non-zero unused pad bits. Whitespace in encoded input is not ignored. This is encoding, not encryption: Base64 provides no confidentiality or integrity.

See the accompanying summary, architecture, learning explanation, and run guide.


## Verification record

Built locally with GNU C++ 14.2.0 in Release mode using `-Wall -Wextra -Wpedantic -Werror`; CTest passed 1/1. Regression coverage includes RFC 4648 vectors, binary round trips, malformed lengths and alphabet characters, padding placement, canonical pad bits, output cleanup after malformed input, and rejection of padding in non-final blocks. GitHub Actions Base64Kit run #2 (run ID `50869083036`, follow-up test-hardening commit `350575f686290d5873a032068de7b36b7709c4e4`) completed successfully on 2026-12-22. The build-test job's checkout, Release configuration, strict-warning build, regression tests, CLI encode/decode round trip, and final completion steps all succeeded. Project 31 is complete; Project 32 has not started.
