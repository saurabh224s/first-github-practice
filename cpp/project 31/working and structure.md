# Architecture and working structure

- `include/base64kit/base64.hpp`: public `encode` and `decode` API.
- `src/base64.cpp`: alphabet mapping, 24-bit grouping, padding, and strict decoder validation.
- `app/main.cpp`: binary file/stdin handling and CLI diagnostics.
- `tests/test_base64.cpp`: known vectors, binary round trips, and malformed-input tests.
- `sample/input.txt`: sample plain text.
- `CMakeLists.txt`: C++20 targets, CTest registration, and strict compiler warnings.

## Data flow

```text
encode: bytes -> 3-byte groups -> 4 Base64 symbols -> output
decode: 4 symbols -> validate alphabet/padding -> 24-bit group -> 1–3 bytes
```

The implementation processes the input in groups and builds a result string. Encoding and decoding are O(n) time and O(n) output storage. The CLI currently reads the complete input into memory; streaming is a possible future extension. The decoder requires input length divisible by four and rejects whitespace rather than silently normalizing it.
