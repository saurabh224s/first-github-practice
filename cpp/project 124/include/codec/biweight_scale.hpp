#pragma once
#include <cstddef>
#include <span>
#include <vector>
namespace codec {
struct RunSummary { std::size_t start{}; std::size_t length{}; long double mean_absolute_magnitude{}; };
struct BiweightScaleProfile {
    std::size_t observation_count{};
    std::vector<RunSummary> runs;
    long double median_magnitude{};
    long double mad{};
    long double biweight_scale{};
};
BiweightScaleProfile estimate_run_magnitude_biweight_scale(std::span<const int> residuals, long double tuning_constant = 9.0L);
}
