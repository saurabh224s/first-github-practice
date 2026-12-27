#pragma once
#include <cstddef>
#include <span>
#include <vector>
namespace codec {
struct MagnitudeRun { std::size_t start_index{}; std::size_t length{}; long double mean_absolute_magnitude{}; };
struct QnScaleProfile { std::size_t observation_count{}; std::vector<MagnitudeRun> runs; std::size_t pairwise_distance_count{}; std::size_t order_statistic_rank{}; long double raw_qn{}; long double robust_scale{}; };
[[nodiscard]] QnScaleProfile estimate_run_magnitude_qn_scale(std::span<const int> residuals);
} // namespace codec
