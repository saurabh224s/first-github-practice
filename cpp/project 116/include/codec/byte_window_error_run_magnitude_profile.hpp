#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace codec {

struct ErrorRunMagnitude {
    std::size_t start_index{};
    std::size_t length{};
    int sign{};
    long double total_absolute_magnitude{};
    long double mean_absolute_magnitude{};
    int peak_absolute_residual{};
};

struct ErrorRunMagnitudeProfile {
    std::size_t observation_count{};
    std::size_t run_count{};
    long double total_absolute_magnitude{};
    long double mean_run_magnitude{};
    long double minimum_run_mean_magnitude{};
    long double maximum_run_mean_magnitude{};
    std::vector<ErrorRunMagnitude> runs;
};

// A run is a maximal adjacent sequence with the same residual sign.
// Zero is its own sign category. Empty input produces an empty profile.
[[nodiscard]] ErrorRunMagnitudeProfile analyze_error_run_magnitude_profile(
    std::span<const int> residuals);

}  // namespace codec
