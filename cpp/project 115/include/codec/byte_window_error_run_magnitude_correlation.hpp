#pragma once
#include <cstddef>
#include <span>
namespace codec {
struct ErrorRunMagnitudeCorrelation {
    std::size_t observation_count{};
    std::size_t run_count{};
    double coefficient{};
    bool defined{};
};
// Pearson correlation across runs: run length versus mean absolute residual magnitude.
// Residual signs define maximal runs; zero is a separate sign category.
[[nodiscard]] ErrorRunMagnitudeCorrelation analyze_error_run_magnitude_correlation(
    std::span<const int> residuals);
}  // namespace codec
