#include "adler32kit/adler32.hpp"
namespace adler32kit {
namespace { constexpr std::uint32_t base = 65521U; }
std::uint32_t update(const std::uint32_t state, const std::span<const std::byte> bytes) noexcept {
  std::uint32_t s1 = state & 0xffffU;
  std::uint32_t s2 = (state >> 16U) & 0xffffU;
  for (const std::byte value : bytes) {
    s1 = (s1 + std::to_integer<std::uint8_t>(value)) % base;
    s2 = (s2 + s1) % base;
  }
  return (s2 << 16U) | s1;
}
std::uint32_t checksum(const std::span<const std::byte> bytes) noexcept {
  return update(initial_state, bytes);
}
}  // namespace adler32kit
