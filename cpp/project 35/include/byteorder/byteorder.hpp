#pragma once

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace byteorder {

enum class Order { big, little };

// Encodes every uint64_t as exactly eight bytes in the requested byte order.
std::vector<std::uint8_t> encode(std::uint64_t value, Order order);

// Decodes one to eight bytes. On failure, output is unchanged and error is set.
bool decode(std::span<const std::uint8_t> bytes, Order order,
            std::uint64_t& output, std::string& error);

}  // namespace byteorder
