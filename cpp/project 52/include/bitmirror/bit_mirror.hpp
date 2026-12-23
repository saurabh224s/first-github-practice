#pragma once
#include <cstdint>
#include <stdexcept>
namespace bitmirror {
// Reverse exactly the lowest width bits. Bits above width are discarded.
// Width must be in [1, 64].
std::uint64_t reverse_low_bits(std::uint64_t value, unsigned width);
}
