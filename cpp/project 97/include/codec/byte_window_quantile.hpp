#pragma once
#include "codec/byte_position_select.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
namespace codec {
// Selects the byte at zero-based unsigned-sorted rank in [begin,end).
// Returns nullopt for an empty/invalid window or an unavailable rank.
[[nodiscard]] std::optional<std::uint8_t> byte_quantile_in_window(
    const BytePositionIndex& index, std::size_t begin, std::size_t end,
    std::size_t rank);
}  // namespace codec
