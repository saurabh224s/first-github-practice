#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace byte_upper_bound {

// Returns the first index whose value is strictly greater than target.
// The input must be sorted in nondecreasing order; otherwise throws
// std::invalid_argument. Returns values.size() when no value is greater.
[[nodiscard]] std::size_t find(std::span<const std::uint8_t> values,
                               std::uint8_t target);

} // namespace byte_upper_bound
