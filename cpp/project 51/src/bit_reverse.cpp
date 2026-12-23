#include "bitreverse/bit_reverse.hpp"
namespace bitreverse {
std::uint64_t reverse_bits(std::uint64_t value) noexcept {
  std::uint64_t result = 0;
  for (unsigned i = 0; i < 64; ++i) {
    result = (result << 1U) | (value & 1U);
    value >>= 1U;
  }
  return result;
}
}
