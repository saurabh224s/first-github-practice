#pragma once
#include <cstddef>
#include <cstdint>
#include <span>

namespace byte_lower_bound {
// Returns the first index whose value is >= target, or values.size() if none.
// Throws std::invalid_argument when values are not sorted in nondecreasing order.
[[nodiscard]] std::size_t find(std::span<const std::uint8_t> values, std::uint8_t target);
}
