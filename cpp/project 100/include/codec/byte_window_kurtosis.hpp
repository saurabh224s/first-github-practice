#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>
#include <optional>

namespace codec {

struct ByteWindowKurtosis {
    std::size_t count{};
    double mean{};
    double population_variance{};
    double population_fourth_central_moment{};
    // Fisher excess kurtosis: standardized fourth moment minus 3.
    // Undefined when the window has zero variance.
    std::optional<double> standardized_excess_kurtosis;
};

// Computes population excess kurtosis for unsigned bytes in [begin, end).
// Returns nullopt for an empty, reversed, or data-free window.
[[nodiscard]] std::optional<ByteWindowKurtosis> byte_kurtosis_in_window(
    const BytePositionIndex& index, std::size_t begin, std::size_t end);

}  // namespace codec
