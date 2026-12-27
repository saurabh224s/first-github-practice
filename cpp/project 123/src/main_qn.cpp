#include "codec/qn_scale.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto p = codec::estimate_run_magnitude_qn_scale(residuals);
    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << p.observation_count << "\nruns=" << p.runs.size()
              << "\npairwise_distances=" << p.pairwise_distance_count
              << "\norder_statistic_rank=" << p.order_statistic_rank
              << "\nraw_qn=" << p.raw_qn << "\nrobust_scale=" << p.robust_scale << '\n';
}
