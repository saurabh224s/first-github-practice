#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace codec {

struct ByteWindowCorrelation {
    std::size_t count{};
    double left_mean{};
    double right_mean{};
    double population_covariance{};
    double left_population_variance{};
    double right_population_variance{};
    // Undefined when either input window has zero variance.
    std::optional<double> pearson_correlation;
};

// Computes Pearson correlation for paired unsigned-byte observations.
// Inputs must have equal length and contain at least two observations.
// Returns nullopt for unequal lengths or fewer than two observations.
[[nodiscard]] std::optional<ByteWindowCorrelation> byte_window_correlation(
    std::span<const std::uint8_t> left,
    std::span<const std::uint8_t> right);

}  // namespace codec
