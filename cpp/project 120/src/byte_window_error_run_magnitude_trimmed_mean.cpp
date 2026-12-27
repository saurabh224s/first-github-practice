#include "codec/byte_window_error_run_magnitude_trimmed_mean.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
}
ErrorRunMagnitudeTrimmedMean trimmed_mean_of_error_run_magnitudes(
    std::span<const int> residuals, std::size_t trim_each_tail_count) {
    ErrorRunMagnitudeTrimmedMean result;
    result.observation_count = residuals.size();
    result.trim_each_tail_count = trim_each_tail_count;
    if (residuals.empty()) {
        if (trim_each_tail_count != 0)
            throw std::invalid_argument("cannot trim an empty run collection");
        return result;
    }
    std::size_t start = 0, length = 0;
    int run_sign = sign_of(residuals.front());
    long double magnitude_sum = 0.0L;
    const auto finish_run = [&] {
        result.runs.push_back({start, length,
            magnitude_sum / static_cast<long double>(length)});
    };
    for (std::size_t i = 0; i < residuals.size(); ++i) {
        const int current_sign = sign_of(residuals[i]);
        if (length != 0 && current_sign != run_sign) {
            finish_run();
            start = i; length = 0; magnitude_sum = 0.0L; run_sign = current_sign;
        }
        magnitude_sum += std::fabs(static_cast<long double>(residuals[i]));
        ++length;
    }
    finish_run();
    const std::size_t run_count = result.runs.size();
    if (trim_each_tail_count > (run_count - 1) / 2)
        throw std::invalid_argument("trim count must retain at least one run");
    std::vector<std::pair<long double, std::size_t>> ranked;
    ranked.reserve(run_count);
    long double total = 0.0L;
    for (std::size_t i = 0; i < run_count; ++i) {
        const auto value = result.runs[i].mean_absolute_magnitude;
        ranked.emplace_back(value, i); total += value;
    }
    result.original_mean_of_run_means = total / static_cast<long double>(run_count);
    std::sort(ranked.begin(), ranked.end(), [](const auto& left, const auto& right) {
        if (left.first != right.first) return left.first < right.first;
        return left.second < right.second;
    });
    const std::size_t first = trim_each_tail_count;
    const std::size_t last = run_count - trim_each_tail_count;
    long double retained_sum = 0.0L;
    std::vector<bool> keep(run_count, false);
    for (std::size_t rank = first; rank < last; ++rank) {
        const auto original_index = ranked[rank].second;
        keep[original_index] = true; retained_sum += ranked[rank].first;
    }
    for (std::size_t i = 0; i < run_count; ++i)
        (keep[i] ? result.retained_run_indices : result.trimmed_run_indices).push_back(i);
    const auto retained_count = run_count - 2 * trim_each_tail_count;
    result.trimmed_mean_of_run_means = retained_sum / static_cast<long double>(retained_count);
    return result;
}
} // namespace codec
