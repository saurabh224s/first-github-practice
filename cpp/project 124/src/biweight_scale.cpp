#include "codec/biweight_scale.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double median(std::vector<long double> values) {
    if (values.empty()) return 0.0L;
    std::sort(values.begin(), values.end());
    const auto middle = values.size() / 2;
    if (values.size() % 2 != 0) return values[middle];
    return (values[middle - 1] + values[middle]) / 2.0L;
}
}
BiweightScaleProfile estimate_run_magnitude_biweight_scale(std::span<const int> residuals, long double tuning_constant) {
    if (!std::isfinite(tuning_constant) || tuning_constant <= 0.0L)
        throw std::invalid_argument("tuning_constant must be finite and positive");
    BiweightScaleProfile result;
    result.observation_count = residuals.size();
    for (std::size_t begin = 0; begin < residuals.size();) {
        const int sign = sign_of(residuals[begin]);
        std::size_t end = begin;
        long double total = 0.0L;
        while (end < residuals.size() && sign_of(residuals[end]) == sign) {
            total += std::fabs(static_cast<long double>(residuals[end]));
            ++end;
        }
        result.runs.push_back({begin, end - begin, total / static_cast<long double>(end - begin)});
        begin = end;
    }
    std::vector<long double> values;
    values.reserve(result.runs.size());
    for (const auto& run : result.runs) values.push_back(run.mean_absolute_magnitude);
    result.median_magnitude = median(values);
    std::vector<long double> deviations;
    deviations.reserve(values.size());
    for (const auto value : values) deviations.push_back(std::fabs(value - result.median_magnitude));
    result.mad = median(std::move(deviations));
    if (values.size() < 2 || result.mad == 0.0L) return result;
    long double numerator = 0.0L;
    long double denominator_sum = 0.0L;
    for (const auto value : values) {
        const long double u = (value - result.median_magnitude) / (tuning_constant * result.mad);
        if (std::fabs(u) >= 1.0L) continue;
        const long double one_minus_u2 = 1.0L - u * u;
        numerator += (value - result.median_magnitude) * (value - result.median_magnitude)
                   * one_minus_u2 * one_minus_u2 * one_minus_u2 * one_minus_u2;
        denominator_sum += one_minus_u2 * (1.0L - 5.0L * u * u);
    }
    const long double denominator = std::fabs(denominator_sum);
    if (denominator > 0.0L)
        result.biweight_scale = std::sqrt(static_cast<long double>(values.size()) * numerator) / denominator;
    return result;
}
}
