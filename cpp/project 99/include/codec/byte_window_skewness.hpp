#pragma once
#include "codec/byte_position_select.hpp"
#include <cstddef>
#include <optional>
namespace codec {
struct ByteWindowSkewness {
    std::size_t count{};
    double mean{};
    double population_variance{};
    double population_third_central_moment{};
    // Undefined for a constant window (zero variance).
    std::optional<double> standardized_skewness;
};
// Computes population skewness for unsigned bytes in [begin, end).
// Returns nullopt when the window is empty, reversed, or contains no bytes.
[[nodiscard]] std::optional<ByteWindowSkewness> byte_skewness_in_window(
    const BytePositionIndex& index, std::size_t begin, std::size_t end);
}  // namespace codec
