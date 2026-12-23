#include "bitgap/bit_gap.hpp"
#include <bit>
namespace bitgap {
unsigned longest_binary_gap(std::uint64_t value) noexcept {
  if (value == 0) return 0;
  unsigned best = 0;
  unsigned current = 0;
  bool seen_one = false;
  for (unsigned i = 0; i < 64; ++i) {
    const bool set = ((value >> i) & std::uint64_t{1}) != 0;
    if (set) {
      if (seen_one && current > best) best = current;
      seen_one = true;
      current = 0;
    } else if (seen_one) {
      ++current;
    }
  }
  return best;
}
}
