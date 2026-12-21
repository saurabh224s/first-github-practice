# Beginner-to-advanced explanation

## Beginner: why Base64 exists

Text channels and protocols sometimes need to carry arbitrary bytes. Base64 represents each group of up to three input bytes as four printable characters. It changes representation; it does not hide data.

## Intermediate: bit packing

Three bytes contain 24 bits. Split those bits into four six-bit values. Each value indexes the 64-character alphabet `A-Z`, `a-z`, `0-9`, `+`, `/`. If the final group has only one input byte, emit two alphabet characters and `==`. If it has two bytes, emit three alphabet characters and `=`.

## Advanced: strict decoding

A decoder must validate more than the alphabet. Padding can appear only in the final quartet. `xx==` requires the low four bits of the second sextet to be zero; `xxx=` requires the low two bits of the third sextet to be zero. These checks reject non-canonical encodings. This implementation also rejects whitespace and URL-safe symbols.

The library accepts `std::string_view`, so embedded NUL and high-bit bytes are treated as data. Decode returns `false` and a diagnostic for malformed input and clears partial output on failure. The CLI uses binary file streams and writes decoded bytes with `ostream::write`.
