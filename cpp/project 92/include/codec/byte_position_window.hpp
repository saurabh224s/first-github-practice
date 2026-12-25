#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>

namespace codec {

// Half-open index range into one byte's sorted occurrence-position vector.
struct BytePositionWindow {
    std::size_t first_index{};
    std::size_t one_past_last_index{};

    [[nodiscard]] std::size_t size() const noexcept {
        return one_past_last_index - first_index;
    }
    [[nodiscard]] bool empty() const noexcept { return first_index == one_past_last_index; }
};

// Finds occurrences of value whose original input positions are in [begin, end).
// The returned indices address index.positions[value]; they are not input offsets.
[[nodiscard]] BytePositionWindow position_window(
    const BytePositionIndex& index,
    std::uint8_t value,
    std::size_t begin,
    std::size_t end) noexcept;

}  // namespace codec
