#pragma once

#include <cstddef>
#include <span>
#include <vector>

namespace codec {

struct ErrorRunDistribution {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::size_t shortest_run{};
    std::size_t longest_run{};
    double mean_run_length{};
    double median_run_length{};
    // Index k stores the number of runs whose length is exactly k.
    std::vector<std::size_t> frequency_by_length;
};

// Groups adjacent residuals by sign (negative, zero, positive), then summarizes
// the resulting run lengths. Empty input yields all-zero statistics.
[[nodiscard]] ErrorRunDistribution analyze_error_run_distribution(
    std::span<const int> residuals);

}  // namespace codec
