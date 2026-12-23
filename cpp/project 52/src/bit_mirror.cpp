#include "bitmirror/bit_mirror.hpp"
namespace bitmirror {
std::uint64_t reverse_low_bits(std::uint64_t value, unsigned width) {
  if (width == 0 || width > 64) throw std::invalid_argument("width must be between 1 and 64");
  std::uint64_t result = 0;
  for (unsigned i = 0; i < width; ++i) {
    result = (result << 1U) | (value & 1U);
    value >>= 1U;
  }
  return result;
}
}
