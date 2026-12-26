#include "codec/byte_window_error_run_magnitude_quantiles.hpp"
#include <iomanip>
#include <iostream>
#include <vector>
int main() {
    const std::vector<int> residuals{1,2,-2,-4,3,6,9,-1,-3};
    const auto r=codec::analyze_error_run_magnitude_quantiles(residuals);
    std::cout<<std::fixed<<std::setprecision(3)
      <<"observations="<<r.observation_count<<"\nruns="<<r.run_count
      <<"\nminimum="<<r.minimum<<"\nmedian="<<r.median
      <<"\np90="<<r.percentile_90<<"\np95="<<r.percentile_95
      <<"\nmaximum="<<r.maximum<<"\n";
}
