#include "codec/sn_scale.hpp"
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double median(std::vector<long double> values) {
    if (values.empty()) return 0.0L;
    std::sort(values.begin(), values.end());
    const auto mid = values.size() / 2;
    if (values.size() % 2 != 0) return values[mid];
    return values[mid - 1] / 2.0L + values[mid] / 2.0L;
}
}
SnScaleProfile estimate_run_magnitude_sn(std::span<const int> residuals) {
    SnScaleProfile result;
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
    const auto count = result.runs.size();
    if (count == 0) return result;
    std::vector<long double> values;
    values.reserve(count);
    for (const auto& run : result.runs) values.push_back(run.mean_absolute_magnitude);
    result.inner_medians.reserve(count);
    for (const auto value : values) {
        std::vector<long double> distances;
        distances.reserve(count);
        for (const auto other : values) distances.push_back(std::fabs(value - other));
        result.inner_medians.push_back(median(std::move(distances)));
    }
    result.raw_sn = median(result.inner_medians);
    result.normal_consistent_sn = 1.1926L * result.raw_sn;
    return result;
}
} // namespace codec
