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
