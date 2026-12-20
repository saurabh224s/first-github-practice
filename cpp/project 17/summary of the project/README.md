# HexCodec — C++ Project 17

HexCodec is a small C++20 library and CLI for converting arbitrary byte strings to and from hexadecimal. Encoding emits lowercase digits. Decoding accepts uppercase or lowercase digits and rejects odd-length input and invalid characters.

## Features
- Encode arbitrary bytes as two hex digits per byte.
- Decode hexadecimal text into the original bytes.
- Binary-safe library API using `std::string_view` and `std::string`.
- Clear validation errors.
- No third-party dependencies.

The CLI accepts a mode and one argument: `encode <text>` or `decode <hex>`. Because shell arguments cannot contain NUL bytes, use the library API for arbitrary binary data.
