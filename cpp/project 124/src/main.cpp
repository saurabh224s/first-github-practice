#include "codec/biweight_scale.hpp"
#include <iomanip>
#include <iostream>
#include <vector>
int main() {
    const std::vector<int> residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto profile = codec::estimate_run_magnitude_biweight_scale(residuals);
    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << profile.observation_count << '\n'
              << "runs=" << profile.runs.size() << '\n'
              << "median_magnitude=" << profile.median_magnitude << '\n'
              << "mad=" << profile.mad << '\n'
              << "biweight_scale=" << profile.biweight_scale << '\n';
}
