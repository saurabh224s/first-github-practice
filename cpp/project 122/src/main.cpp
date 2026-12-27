#include "codec/byte_window_error_run_magnitude_mad_scale.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
 constexpr std::array residuals{1,2,-2,-4,3,6,9,-1,-3};
 const auto p=codec::estimate_run_magnitude_mad_scale(residuals);
 std::cout<<std::fixed<<std::setprecision(3)<<"observations="<<p.observation_count
 <<"\nruns="<<p.runs.size()<<"\nmedian_magnitude="<<p.median_magnitude
 <<"\nmad="<<p.median_absolute_deviation<<"\nnormal_consistent_scale="<<p.normal_consistent_scale<<'\n';
}
