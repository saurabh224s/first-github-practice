#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace byte_binary_search {

// Returns the first index of target in sorted values, or std::nullopt.
// Throws std::invalid_argument if values are not sorted in nondecreasing order.
[[nodiscard]] std::optional<std::size_t> find_first(
    std::span<const std::uint8_t> values, std::uint8_t target);

} // namespace byte_binary_search
