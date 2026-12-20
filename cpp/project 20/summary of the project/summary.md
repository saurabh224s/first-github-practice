# GlobScout — Project Summary

GlobScout is a small C++20 library and command-line tool that tests wildcard patterns against candidate strings.

## Features
- `*` matches any sequence of bytes, including an empty sequence.
- `?` matches exactly one byte.
- Backslash escapes the next byte so wildcard symbols can be matched literally.
- Repeated adjacent stars are normalized.
- Invalid trailing escape characters are reported.
- The CLI accepts a pattern followed by one or more candidate strings.

## Scope and limitations
Matching is byte-oriented and case-sensitive. This tool does not enumerate directories, expand shell globs, or interpret character classes such as `[a-z]`. The shell may expand wildcard characters before the program receives them; quote patterns when invoking from a shell.
