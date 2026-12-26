#pragma once
#include <cstddef>
#include <span>
#include <vector>
namespace codec {
struct ErrorRunMagnitudeQuantiles {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::vector<long double> sorted_run_mean_magnitudes;
    long double minimum{}, median{}, percentile_90{}, percentile_95{}, maximum{};
};
// Percentiles use nearest-rank: one-based rank ceil(p * run_count).
[[nodiscard]] ErrorRunMagnitudeQuantiles analyze_error_run_magnitude_quantiles(std::span<const int> residuals);
}  // namespace codec
