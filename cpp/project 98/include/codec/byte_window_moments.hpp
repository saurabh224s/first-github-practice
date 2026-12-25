#pragma once
#include "codec/byte_position_select.hpp"
#include <cstddef>
#include <optional>
namespace codec {
struct ByteWindowMoments {
    std::size_t count{};
    double mean{};
    double population_variance{};
    double population_standard_deviation{};
};
// Returns nullopt for an empty/reversed window or a window with no bytes.
// The end boundary is exclusive; values are interpreted as unsigned bytes.
[[nodiscard]] std::optional<ByteWindowMoments> byte_moments_in_window(
    const BytePositionIndex& index, std::size_t begin, std::size_t end);
}  // namespace codec
