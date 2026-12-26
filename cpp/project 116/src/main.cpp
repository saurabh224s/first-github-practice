#include "codec/byte_window_error_run_magnitude_profile.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto profile = codec::analyze_error_run_magnitude_profile(residuals);

    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << profile.observation_count << '\n'
              << "runs=" << profile.run_count << '\n'
              << "total_absolute_magnitude=" << profile.total_absolute_magnitude << '\n'
              << "mean_run_magnitude=" << profile.mean_run_magnitude << '\n'
              << "minimum_run_mean_magnitude=" << profile.minimum_run_mean_magnitude << '\n'
              << "maximum_run_mean_magnitude=" << profile.maximum_run_mean_magnitude << '\n';
    for (const auto& run : profile.runs) {
        std::cout << "run start=" << run.start_index
                  << " length=" << run.length
                  << " sign=" << run.sign
                  << " total=" << run.total_absolute_magnitude
                  << " mean=" << run.mean_absolute_magnitude
                  << " peak=" << run.peak_absolute_residual << '\n';
    }
}
