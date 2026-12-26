#include "codec/byte_window_error_run_magnitude_quantiles.hpp"
#include <algorithm>
#include <cmath>
namespace codec {
namespace {
int sign_of(int v) noexcept { return (v > 0) - (v < 0); }
long double nearest_rank(const std::vector<long double>& v, long double p) {
    if (v.empty()) return 0.0L;
    const auto rank = static_cast<std::size_t>(std::ceil(p * static_cast<long double>(v.size())));
    return v[std::max<std::size_t>(1, rank) - 1];
}
}
ErrorRunMagnitudeQuantiles analyze_error_run_magnitude_quantiles(std::span<const int> residuals) {
    ErrorRunMagnitudeQuantiles out;
    out.observation_count = residuals.size();
    if (residuals.empty()) return out;
    std::size_t length = 0;
    int run_sign = sign_of(residuals.front());
    long double sum = 0.0L;
    const auto finish = [&] { out.sorted_run_mean_magnitudes.push_back(sum / static_cast<long double>(length)); };
    for (const int value : residuals) {
        const int s = sign_of(value);
        if (length != 0 && s != run_sign) { finish(); length = 0; sum = 0.0L; run_sign = s; }
        sum += std::fabs(static_cast<long double>(value));
        ++length;
    }
    finish();
    auto& v = out.sorted_run_mean_magnitudes;
    std::sort(v.begin(), v.end());
    out.run_count = v.size();
    out.minimum = v.front(); out.maximum = v.back();
    if (v.size() % 2 == 0) out.median = (v[v.size()/2-1] + v[v.size()/2]) / 2.0L;
    else out.median = v[v.size()/2];
    out.percentile_90 = nearest_rank(v, 0.90L);
    out.percentile_95 = nearest_rank(v, 0.95L);
    return out;
}
}  // namespace codec
