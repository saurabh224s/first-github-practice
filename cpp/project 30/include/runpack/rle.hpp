#pragma once
#include <cstdint>
#include <span>
#include <vector>
namespace runpack {
[[nodiscard]] std::vector<std::uint8_t> encode(std::span<const std::uint8_t> input);
[[nodiscard]] bool decode(std::span<const std::uint8_t> encoded, std::vector<std::uint8_t>& output);
}
