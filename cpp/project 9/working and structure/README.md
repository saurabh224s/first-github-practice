# Working and structure

## Architecture
- `include/hashtrail.hpp`: digest type and public API.
- `src/hashtrail.cpp`: SHA-256 padding, 512-bit block schedule, 64 compression rounds, file input and hexadecimal formatting.
- `src/main.cpp`: argument parsing, hash/verify commands and exit codes.
- `tests/hashtrail_test.cpp`: known-answer tests and file API test.
- `CMakeLists.txt`: C++20 targets, CTest registration and strict GCC/Clang warnings.

## Data flow
1. CLI validates command shape and opens the requested file in binary mode.
2. The file bytes are passed to the SHA-256 routine.
3. SHA-256 appends the 1-bit marker, zero padding and 64-bit big-endian bit length.
4. Each 512-bit block expands to 64 words and updates eight 32-bit state words.
5. The 256-bit result is formatted as 64 lowercase hexadecimal characters.
6. Verify mode compares the digest with the normalized expected value.

## Complexity
For n input bytes, hashing takes O(n) time. The current file helper uses O(n) memory because it reads the file into a string. The compression routine itself uses fixed O(1) working memory per block.
