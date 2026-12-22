#include "bitcountkit/bit_count.hpp"
#include <bit>
namespace bitcountkit {
unsigned count_set_bits(const std::uint64_t value) noexcept {
  return static_cast<unsigned>(std::popcount(value));
}
unsigned hamming_distance(const std::uint64_t lhs, const std::uint64_t rhs) noexcept {
  return count_set_bits(lhs ^ rhs);
}
unsigned count_leading_zeros(const std::uint64_t value) noexcept {
  return static_cast<unsigned>(std::countl_zero(value));
}
unsigned count_trailing_zeros(const std::uint64_t value) noexcept {
  return static_cast<unsigned>(std::countr_zero(value));
}
}  // namespace bitcountkit
