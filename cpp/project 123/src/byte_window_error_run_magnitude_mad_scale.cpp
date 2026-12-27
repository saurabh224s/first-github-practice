#include "codec/byte_window_error_run_magnitude_mad_scale.hpp"
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>
namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double magnitude(int value) noexcept { return std::fabs(static_cast<long double>(value)); }
long double median(std::vector<long double> values) {
 if (values.empty()) return 0.0L;
 std::sort(values.begin(), values.end());
 const auto mid=values.size()/2;
 return values.size()%2 ? values[mid] : values[mid-1]/2.0L+values[mid]/2.0L;
}
}
MadScaleProfile estimate_run_magnitude_mad_scale(std::span<const int> residuals) {
 MadScaleProfile result; result.observation_count=residuals.size();
 std::vector<long double> means;
 for(std::size_t i=0;i<residuals.size();) {
  const auto start=i; const int sign=sign_of(residuals[i]); long double total=0;
  while(i<residuals.size() && sign_of(residuals[i])==sign) total+=magnitude(residuals[i++]);
  const auto length=i-start; const auto mean=total/static_cast<long double>(length);
  result.runs.push_back({start,length,mean}); means.push_back(mean);
 }
 result.median_magnitude=median(means);
 std::vector<long double> deviations; deviations.reserve(means.size());
 for(const auto value:means) deviations.push_back(std::fabs(value-result.median_magnitude));
 result.median_absolute_deviation=median(std::move(deviations));
 result.normal_consistent_scale=result.median_absolute_deviation*1.482602218505602L;
 return result;
}
}  // namespace codec
