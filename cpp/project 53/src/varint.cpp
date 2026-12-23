#include "varint/varint.hpp"
namespace varint {
std::vector<std::uint8_t> encode_u64(std::uint64_t value) {
  std::vector<std::uint8_t> out;
  do {
    auto byte = static_cast<std::uint8_t>(value & 0x7fU);
    value >>= 7U;
    if (value != 0) byte = static_cast<std::uint8_t>(byte | 0x80U);
    out.push_back(byte);
  } while (value != 0);
  return out;
}
bool decode_u64(std::span<const std::uint8_t> bytes, std::uint64_t& value) noexcept {
  if (bytes.empty() || bytes.size() > 10) return false;
  std::uint64_t decoded = 0;
  for (std::size_t i = 0; i < bytes.size(); ++i) {
    const auto byte = bytes[i];
    if (i == 9 && (byte & 0xfeU) != 0) return false;
    decoded |= static_cast<std::uint64_t>(byte & 0x7fU) << (7U * i);
    const bool more = (byte & 0x80U) != 0;
    if (!more) {
      if (i + 1 != bytes.size()) return false;
      if (i != 0 && (byte & 0x7fU) == 0) return false;
      value = decoded;
      return true;
    }
    if (i == 9) return false;
  }
  return false;
}
}
