#pragma once
#include <cstdint>
#include <span>
#include <vector>
namespace varint {
[[nodiscard]] std::vector<std::uint8_t> encode_u64(std::uint64_t value);
[[nodiscard]] bool decode_u64(std::span<const std::uint8_t> bytes, std::uint64_t& value) noexcept;
}
