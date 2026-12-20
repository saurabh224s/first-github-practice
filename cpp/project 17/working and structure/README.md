# Architecture and working structure

- `include/hexcodec/hexcodec.hpp`: public encode/decode functions.
- `src/hexcodec.cpp`: nibble conversion and byte-to-hex mapping.
- `src/main.cpp`: command-line mode selection and error handling.
- `tests/test_hexcodec.cpp`: round-trip, binary, case, and invalid-input tests.
- `CMakeLists.txt`: library, CLI, and CTest targets.

## Algorithms
Encoding visits each byte once and emits its high and low four-bit nibbles as hex digits. Decoding validates an even digit count, maps each pair to two nibbles, combines them into one byte, and appends the byte to the output.

Both operations are O(N) time. Encoding uses O(2N) output storage; decoding uses O(N/2) output storage.
