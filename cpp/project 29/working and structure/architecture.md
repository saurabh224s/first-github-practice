# Architecture and working structure

```text
file or stdin -> binary stream -> 8 KiB buffer -> FNV-1a update -> digest + byte count -> CLI formatter
```

- `project/filestamp.hpp`: public `Digest`, `fingerprint`, and `to_hex` API.
- `project/filestamp.cpp`: streaming FNV-1a implementation.
- `project/main.cpp`: file/stdin selection and diagnostics.
- `tests/test_filestamp.cpp`: known vectors, empty/binary input, determinism, formatting.
- `sample/example.txt`: sample text.

For each byte `b`, FNV-1a performs `hash = (hash XOR b) * prime` in unsigned 64-bit arithmetic. Unsigned overflow is defined modulo 2^64. Time is O(n); auxiliary memory is O(1), fixed at one 8 KiB buffer.
