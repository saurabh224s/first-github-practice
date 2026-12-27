#pragma once
#include <cstddef>
#include <span>
#include <vector>

namespace codec {
struct RunMagnitude {
    std::size_t start{};
    std::size_t length{};
    long double mean_absolute_magnitude{};
};
struct SnScaleProfile {
    std::size_t observation_count{};
    std::vector<RunMagnitude> runs;
    std::vector<long double> inner_medians;
    long double raw_sn{};
    long double normal_consistent_sn{};
};

// The inner medians are returned so learners can inspect each estimator stage.
// Sn = 1.1926 * median_i(median_j(|x_i - x_j|)); no finite-sample correction.
SnScaleProfile estimate_run_magnitude_sn(std::span<const int> residuals);
} // namespace codec
