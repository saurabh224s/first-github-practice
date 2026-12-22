# Learning Notes — BitCountKit

## Beginner
Binary numbers use bits. In `0b1101`, three positions contain 1, so the population count is three.

## Intermediate
XOR compares corresponding bits: equal bits produce zero, different bits produce one. Therefore the Hamming distance between two 64-bit values is the population count of their XOR.

## Advanced
The C++20 `<bit>` header provides `std::popcount`, `std::countl_zero`, and `std::countr_zero` for unsigned integer types. The zero-input result for both zero-count functions is the type width, 64 here. These APIs express portable semantics; compilers may lower them to hardware instructions where available. Unsigned types avoid signed-shift and representation pitfalls.
