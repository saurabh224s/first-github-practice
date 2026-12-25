#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>

namespace codec {

// Returns the first occurrence of value at or after from_position.
[[nodiscard]] std::optional<std::size_t> next_position(
    const BytePositionIndex& index,
    std::uint8_t value,
    std::size_t from_position) noexcept;

// Returns the last occurrence of value strictly before before_position.
[[nodiscard]] std::optional<std::size_t> previous_position(
    const BytePositionIndex& index,
    std::uint8_t value,
    std::size_t before_position) noexcept;

}  // namespace codec
