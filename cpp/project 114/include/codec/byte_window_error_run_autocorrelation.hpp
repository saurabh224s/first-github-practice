#pragma once
#include <cstddef>
#include <span>
namespace codec {
struct ErrorRunAutocorrelation {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::size_t lag{};
    double coefficient{};
    bool defined{};
};
// Pearson correlation between run lengths separated by lag positions.
// Zero residuals form their own sign class. Lag zero is 1 for non-empty input.
// Positive lags need at least two pairs and non-zero variance in both slices.
[[nodiscard]] ErrorRunAutocorrelation analyze_error_run_autocorrelation(
    std::span<const int> residuals, std::size_t lag);
}  // namespace codec
