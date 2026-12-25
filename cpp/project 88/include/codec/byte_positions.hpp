#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace byte_positions {
using PositionLists = std::array<std::vector<std::size_t>, 256>;

// Build an occurrence index. Positions in each list are ascending because
// the input is visited from left to right. The input is never modified.
[[nodiscard]] PositionLists build(std::span<const std::uint8_t> values);

// Return the positions for one byte. The returned reference remains valid
// while the PositionLists object remains alive and is not modified.
[[nodiscard]] const std::vector<std::size_t>& find(
    const PositionLists& index, std::uint8_t value) noexcept;
}  // namespace byte_positions
