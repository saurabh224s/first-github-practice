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
