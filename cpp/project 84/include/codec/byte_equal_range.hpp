#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace byte_equal_range {

struct Range {
    std::size_t first;
    std::size_t last;

    [[nodiscard]] constexpr std::size_t size() const noexcept {
        return last - first;
    }

    [[nodiscard]] constexpr bool empty() const noexcept {
        return first == last;
    }
};

// Returns the half-open [first, last) range of target in sorted values.
// Throws std::invalid_argument when values are not sorted.
[[nodiscard]] Range find(std::span<const std::uint8_t> values,
                         std::uint8_t target);

} // namespace byte_equal_range
