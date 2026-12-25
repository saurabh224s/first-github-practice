#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>
#include <cstdint>

namespace codec {

// Counts occurrences of value at positions strictly before end_position.
// The represented prefix is [0, end_position).
[[nodiscard]] std::size_t rank_before(
    const BytePositionIndex& index,
    std::uint8_t value,
    std::size_t end_position) noexcept;

// Counts occurrences of value in the half-open range [begin_position, end_position).
// Throws std::invalid_argument when begin_position > end_position.
[[nodiscard]] std::size_t rank_in_range(
    const BytePositionIndex& index,
    std::uint8_t value,
    std::size_t begin_position,
    std::size_t end_position);

}  // namespace codec
