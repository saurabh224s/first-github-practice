#pragma once
#include <cstdint>
#include <span>
namespace byte_membership {
[[nodiscard]] bool contains_sorted(std::span<const std::uint8_t> values,
                                   std::uint8_t value);
}
