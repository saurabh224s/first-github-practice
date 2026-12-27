#include "codec/qn_scale.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
namespace codec {
namespace { int sign_of(int value) noexcept { return (value > 0) - (value < 0); } long double magnitude(int value) noexcept { return std::fabs(static_cast<long double>(value)); } }
QnScaleProfile estimate_run_magnitude_qn_scale(std::span<const int> residuals) {
    QnScaleProfile result; result.observation_count = residuals.size(); std::vector<long double> values;
    for (std::size_t i = 0; i < residuals.size();) { const auto start=i; const int sign=sign_of(residuals[i]); long double total=0.0L;
        while(i<residuals.size() && sign_of(residuals[i])==sign) total+=magnitude(residuals[i++]);
        const auto length=i-start; result.runs.push_back({start,length,total/static_cast<long double>(length)}); values.push_back(result.runs.back().mean_absolute_magnitude); }
    const std::size_t n=values.size(); if(n<2) return result;
    std::vector<long double> distances; distances.reserve(n*(n-1)/2);
    for(std::size_t i=0;i<n;++i) for(std::size_t j=i+1;j<n;++j) distances.push_back(std::fabs(values[i]-values[j]));
    std::sort(distances.begin(),distances.end()); const std::size_t h=n/2+1; const std::size_t rank=h*(h-1)/2;
    result.pairwise_distance_count=distances.size(); result.order_statistic_rank=rank; result.raw_qn=distances[rank-1]; result.robust_scale=2.2219L*result.raw_qn; return result;
}
} // namespace codec
