# UriCodec

UriCodec is a dependency-free C++20 percent-encoding utility for URI components. It preserves RFC 3986 unreserved bytes (`A-Z`, `a-z`, `0-9`, `-._~`) and encodes every other byte as uppercase `%HH`. Decoding accepts upper- or lowercase hexadecimal digits and rejects incomplete or non-hex escapes. A literal `+` remains `+`; this is URI component encoding, not HTML form encoding. Input is byte-oriented, so UTF-8 text is encoded byte by byte.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run

```sh
printf 'hello world' | ./build/uricodec_cli encode -
# hello%20world
printf '%s' 'hello%20world' | ./build/uricodec_cli decode -
# hello world
./build/uricodec_cli encode sample/input.txt
```

Decoded output is binary-safe. The CLI returns exit code 2 for usage, file, or malformed-escape errors.

## Verification record

GitHub Actions UriCodec run #3 (run ID `50902173524`, associated with the follow-up regression-test commit `2db5aa6a7493e71add58e680d29491bb8007ff6b`) completed successfully on 2026-12-22. The `build-test` job concluded `success`: Release CMake configuration, strict-warning compilation, CTest regression suite, and CLI encode/decode round trip all passed. The regression executable contains 14 always-active checks, including the guarantee that malformed decoding leaves the caller's existing output unchanged and reports an error. Hosted CI is verified; no separate local run is claimed in this update.
