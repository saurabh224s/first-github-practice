# FileStamp: beginner-to-advanced guide

## Beginner: streams and bytes
A stream supplies data sequentially. Opening a file with `std::ios::binary` avoids text-mode transformations. A byte count is the number of bytes read, not the number of characters or lines.

## Intermediate: incremental hashing
FNV-1a maintains one 64-bit state. For every byte, XOR the byte into the state, then multiply by the FNV prime. Because the state is unsigned, arithmetic wraps modulo 2^64 by language definition. Processing chunks avoids loading an entire file into RAM.

## Advanced: design constraints
The library accepts `std::istream&`, making it reusable for files, string streams, and stdin. The CLI owns file-opening policy; the library owns stream processing. `gcount()` processes the final partial chunk. `bad()` distinguishes I/O failure from normal end-of-file.

## Security boundary
FNV-1a is not cryptographic and is vulnerable to collisions. For security-sensitive integrity checks use a vetted cryptographic hash such as SHA-256 from a maintained library or platform tool. Do not invent a cryptographic construction from this example.
