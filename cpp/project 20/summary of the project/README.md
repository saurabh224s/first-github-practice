# GlobScout — project summary

GlobScout is a dependency-free C++20 library and command-line tool that matches candidate strings against byte-oriented wildcard patterns.

## Features
- `*` matches zero or more bytes, including an empty sequence.
- `?` matches exactly one byte.
- Backslash escapes the next byte so wildcard characters can be matched literally.
- Consecutive `*` tokens are collapsed during pattern parsing.
- A trailing backslash is rejected with `std::invalid_argument`.
- The CLI evaluates one pattern against one or more candidate arguments and prints `MATCH` or `NO_MATCH`.

## Example
```sh
./build/globscout-cli '*.txt' notes.txt image.png report.txt
```
Expected output:
```text
MATCH notes.txt
NO_MATCH image.png
MATCH report.txt
```

## Scope and limitations
GlobScout matches bytes, not Unicode code points or grapheme clusters. It does not enumerate directories, expand patterns against filesystem paths, or implement shell features such as character classes or brace expansion. It is a matcher, not a shell glob expander.

The library API is `globscout::matches(std::string_view pattern, std::string_view candidate)`. It throws `std::invalid_argument` when the pattern ends in an unpaired escape character.

## Technology
- C++20 and the standard library only
- CMake 3.16+
- CTest-based test executable
- GNU/Clang warnings enabled and treated as errors

The project is intended for local learning and reuse. No network access, paid service, or third-party runtime package is required.
