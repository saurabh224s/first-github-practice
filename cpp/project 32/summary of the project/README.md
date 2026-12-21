# Project summary — UriCodec

UriCodec encodes and decodes individual URI components using RFC 3986 percent-encoding rules. The encoder leaves only unreserved ASCII bytes unchanged and writes all other bytes as uppercase hexadecimal escapes. The decoder validates each `%HH` triplet before publishing output. It deliberately does not translate `+` to space and does not parse complete URLs.

Features: reusable C++20 API, binary-safe CLI, file/stdin input, strict malformed-escape diagnostics, CMake build, and 12 deterministic regression checks. Limitations: byte-oriented rather than Unicode-code-point-oriented; no URL parsing, query-form semantics, or streaming output.
