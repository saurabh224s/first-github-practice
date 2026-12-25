#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace codec {

struct BytePositionIndex {
    std::array<std::vector<std::size_t>, 256> positions;
};

// Builds an index of every byte's zero-based positions in input order.
[[nodiscard]] BytePositionIndex build_position_index(
    std::span<const std::uint8_t> input);

// Returns the zero-based position of the occurrence-th byte.
// occurrence is zero-based: 0 means the first occurrence.
// Returns nullopt when that occurrence does not exist.
[[nodiscard]] std::optional<std::size_t> select_position(
    const BytePositionIndex& index,
    std::uint8_t value,
    std::size_t occurrence) noexcept;

}  // namespace codec
