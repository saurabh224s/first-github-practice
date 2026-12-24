#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace byte_kth {

// k is one-based: k == 1 selects the largest value.
// Returns nullopt when k is zero or greater than values.size().
[[nodiscard]] std::optional<std::uint8_t> kth_largest(
    const std::vector<std::uint8_t>& values,
    std::size_t k);

}  // namespace byte_kth
