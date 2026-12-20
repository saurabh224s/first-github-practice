# HexaView explained: beginner to advanced

## 1. What is a binary file?
Text files represent characters using encodings. Binary files can contain any byte value from 0 to 255: images, archives, executables and document formats. A hex viewer prints each byte as two hexadecimal digits.

## 2. Hexadecimal and offsets
Hexadecimal is base 16 (`0`–`9`, `A`–`F`). One byte is exactly two hex digits, so `DE` represents one byte. An offset is the byte position from the beginning; the first byte is at offset zero.

## 3. Why binary mode matters
`std::ifstream(path, std::ios::binary)` prevents text-mode newline translation. Each character is converted through `unsigned char` before becoming `std::uint8_t`, avoiding sign-extension surprises for values above 127.

## 4. Library design
The public header exposes narrow operations rather than mixing CLI parsing with the library. `FileInfo` returns metadata, `read_bytes` enforces a memory limit, `parse_hex_pattern` validates pairs, and `find_pattern` searches bytes.

## 5. Formatting
Each row includes a hexadecimal offset, a fixed-width byte region and an ASCII gutter. Printable bytes appear as characters; control bytes appear as dots.

## 6. Complexity and future improvements
The current search delegates to `std::search`, a clear baseline with O(n*m) worst-case behavior. Large-scale signature scanning could use Boyer–Moore or streaming KMP to search files larger than the in-memory cap. A production forensic tool would additionally need evidence-preservation procedures and stronger metadata handling.

## 7. Exit codes
- `0`: successful operation or found pattern.
- `1`: valid search completed but no match was found.
- `2`: invalid command, malformed input, or file error.
