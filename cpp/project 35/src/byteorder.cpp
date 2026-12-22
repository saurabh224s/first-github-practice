#include "byteorder/byteorder.hpp"

namespace byteorder {

std::vector<std::uint8_t> encode(std::uint64_t value, Order order) {
  std::vector<std::uint8_t> bytes(8);
  for (std::size_t i = 0; i < bytes.size(); ++i) {
    const auto shift = static_cast<unsigned>((order == Order::big ? 7U - i : i) * 8U);
    bytes[i] = static_cast<std::uint8_t>((value >> shift) & 0xffU);
  }
  return bytes;
}

bool decode(std::span<const std::uint8_t> bytes, Order order,
            std::uint64_t& output, std::string& error) {
  if (bytes.empty() || bytes.size() > 8) {
    error = "byte sequence must contain between 1 and 8 bytes";
    return false;
  }

  std::uint64_t value = 0;
  for (const auto byte : bytes) {
    if (order == Order::big) {
      value = (value << 8U) | byte;
    } else {
      // Little-endian input is consumed from the most significant supplied byte.
      value = (value << 8U) | byte;
    }
  }
  if (order == Order::little) {
    value = 0;
    for (std::size_t i = 0; i < bytes.size(); ++i) {
      value |= static_cast<std::uint64_t>(bytes[i]) << (i * 8U);
    }
  }

  output = value;
  error.clear();
  return true;
}

}  // namespace byteorder
