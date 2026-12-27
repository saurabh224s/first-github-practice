#pragma once
#include <cstddef>
#include <span>
#include <vector>
namespace codec {
struct MagnitudeRun { std::size_t start_index{}; std::size_t length{}; long double mean_absolute_magnitude{}; };
struct MadScaleProfile { std::size_t observation_count{}; std::vector<MagnitudeRun> runs; long double median_magnitude{}; long double median_absolute_deviation{}; long double normal_consistent_scale{}; };
[[nodiscard]] MadScaleProfile estimate_run_magnitude_mad_scale(std::span<const int> residuals);
}  // namespace codec
