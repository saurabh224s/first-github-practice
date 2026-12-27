#include "codec/sn_scale.hpp"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto profile = codec::estimate_run_magnitude_sn(residuals);
    std::cout << std::fixed << std::setprecision(6)
              << "observations=" << profile.observation_count << '\n'
              << "runs=" << profile.runs.size() << '\n'
              << "raw_sn=" << profile.raw_sn << '\n'
              << "normal_consistent_sn=" << profile.normal_consistent_sn << '\n';
}
