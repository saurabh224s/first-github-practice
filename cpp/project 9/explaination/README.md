# HashTrail explanation: beginner to advanced

## 1. What is a hash?
A cryptographic hash maps arbitrary input to a fixed-size fingerprint. SHA-256 always returns 256 bits (32 bytes), commonly written as 64 hexadecimal characters. A tiny input change should produce a very different digest.

## 2. Why binary mode?
Files may contain zero bytes and arbitrary byte values. Opening with `std::ios::binary` prevents text-mode newline translation on platforms where it applies.

## 3. SHA-256 pipeline
The algorithm pads the message to a multiple of 512 bits, stores the original bit length in the final 64 bits, parses sixteen big-endian 32-bit words, expands them to 64 words, and performs 64 rounds of bitwise mixing and modular 32-bit addition. Eight state words form the final digest.

## 4. C++ design
The API uses `std::array<uint8_t, 32>` for a fixed-size digest, `std::string_view` for non-owning input, and `std::filesystem::path` for portable paths. Exceptions report file I/O failures; the CLI translates them into a readable message and exit code 2.

## 5. Testing
Known-answer tests compare output with published SHA-256 test vectors for empty input, `abc`, and a 1000-byte repeated input. A temporary binary file checks the file helper. Tests use explicit runtime checks and remain active in Release builds.

## 6. Important limitation
Do not use a checksum as a password hash. Password storage requires a dedicated slow password-hashing scheme with salts. This implementation is educational and should be independently audited before use in security-critical systems.
