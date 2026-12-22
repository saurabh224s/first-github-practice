# Project Summary — BitCountKit

BitCountKit is a small C++20 utility for counting set bits, leading zeroes, and trailing zeroes in an unsigned 64-bit integer. Its reusable library also computes Hamming distance. The CLI uses strict `std::from_chars` parsing and rejects signs, overflow, and trailing characters. The project is dependency-free and builds with CMake.

**Inputs:** one unsigned decimal 64-bit integer.  
**Outputs:** value, population count, leading-zero count, trailing-zero count.  
**Validation:** nine regression scenarios cover zero, all bits set, mixed patterns, Hamming distance, and boundary bit positions.  
**Limitations:** no file input, binary-string parser, or multiword integer support.
