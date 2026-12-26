#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace codec {

struct ByteWindowLinearRegression {
    std::size_t count{};
    double predictor_mean{};
    double response_mean{};
    double slope{};
    double intercept{};
    double predictor_population_variance{};
    double response_population_variance{};
    double population_covariance{};
    // Undefined when the response is constant.
    std::optional<double> coefficient_of_determination;
};

// Fits response = intercept + slope * predictor using paired byte values.
// Returns nullopt for unequal lengths, fewer than two pairs, or a constant
// predictor (for which the least-squares slope is not uniquely defined).
[[nodiscard]] std::optional<ByteWindowLinearRegression>
byte_window_linear_regression(std::span<const std::uint8_t> predictor,
                              std::span<const std::uint8_t> response);

}  // namespace codec
