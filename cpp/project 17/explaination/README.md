# HexCodec: beginner-to-advanced explanation

## Beginner: what is hexadecimal?
Hexadecimal is base 16. It uses digits 0–9 and letters a–f. One byte has 256 possible values, so exactly two hexadecimal digits represent one byte. For example, the ASCII byte for H is 0x48.

## Intermediate: bit operations
To encode a byte, shift it right by four bits to get the high nibble, and mask it with 0x0f to get the low nibble. Each nibble indexes the digit table. Decoding performs the reverse operation: `(high << 4) | low`.

## Advanced: binary safety and validation
The library accepts `std::string_view`, whose length is explicit and can include NUL bytes. It iterates as `unsigned char` during encoding so bytes above 0x7f are not sign-extended. Decoding rejects odd lengths before reading pairs and reports malformed hexadecimal input with a pair index.

The CLI accepts a shell argument, so embedded NUL bytes are not representable there; the library remains binary-safe. Possible extensions include stream-based conversion, separators, uppercase output, and file input/output.
