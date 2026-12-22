#include "bitfieldkit/bit_field.hpp"
#include <limits>
namespace bitfieldkit {
namespace {
bool valid_range(const unsigned offset, const unsigned width) noexcept {
  return width >= 1U && width <= 64U && offset <= 64U - width;
}
std::uint64_t mask_for(const unsigned width) noexcept {
  return width == 64U ? std::numeric_limits<std::uint64_t>::max()
                      : ((std::uint64_t{1} << width) - 1U);
}
}
bool extract(const std::uint64_t value, const unsigned offset, const unsigned width,
             std::uint64_t& result) noexcept {
  if (!valid_range(offset, width)) return false;
  result = (value >> offset) & mask_for(width);
  return true;
}
bool insert(const std::uint64_t original, const unsigned offset, const unsigned width,
            const std::uint64_t field, std::uint64_t& result) noexcept {
  if (!valid_range(offset, width)) return false;
  const auto mask = mask_for(width);
  if ((field & ~mask) != 0U) return false;
  const auto shifted_mask = width == 64U ? mask : (mask << offset);
  const auto shifted_field = width == 64U ? field : (field << offset);
  result = (original & ~shifted_mask) | shifted_field;
  return true;
}
}  // namespace bitfieldkit
