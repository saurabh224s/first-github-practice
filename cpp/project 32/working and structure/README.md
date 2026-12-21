# Architecture and working structure

- `include/uricodec/codec.hpp`: public encode/decode API.
- `src/codec.cpp`: unreserved-byte classification, hex conversion, percent encoder and validating decoder.
- `app/main.cpp`: argument validation, binary file/stdin reading, and output.
- `tests/test_codec.cpp`: always-active checks for RFC 3986 component behavior and malformed input.
- `sample/input.txt`: demonstration data.

Data flow: input bytes → encoder or decoder → result/error → CLI output. Encoding and decoding are O(n) time. The output buffer is O(n); the CLI currently buffers the full input and decoded result. The decoder builds a temporary result and only assigns it on success, so malformed input does not partially overwrite the caller's output.
