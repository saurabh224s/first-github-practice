#pragma once
#include <cstddef>
#include <span>
#include <vector>
namespace codec {
struct ErrorRunMagnitude {
    std::size_t start_index{};
    std::size_t length{};
    long double mean_absolute_magnitude{};
};
struct ErrorRunMagnitudeHuberMean {
    std::size_t observation_count{};
    std::vector<ErrorRunMagnitude> runs;
    long double arithmetic_mean_of_run_means{};
    long double huber_mean_of_run_means{};
    long double delta{};
    std::size_t iterations{};
};
// Estimate run-magnitude location by solving sum(psi((x-mu)/delta))=0.
// delta must be finite and positive. Empty input returns zero-valued aggregates.
ErrorRunMagnitudeHuberMean huber_mean_of_error_run_magnitudes(
    std::span<const int> residuals, long double delta = 1.5L);
}
