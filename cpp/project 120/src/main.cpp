#include "codec/byte_window_error_run_magnitude_trimmed_mean.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto profile = codec::trimmed_mean_of_error_run_magnitudes(residuals, 1);
    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << profile.observation_count << '\n'
              << "runs=" << profile.runs.size() << '\n'
              << "trim_each_tail=" << profile.trim_each_tail_count << '\n'
              << "original_mean=" << static_cast<double>(profile.original_mean_of_run_means) << '\n'
              << "trimmed_mean=" << static_cast<double>(profile.trimmed_mean_of_run_means) << '\n'
              << "trimmed_run_indices=";
    for (std::size_t i = 0; i < profile.trimmed_run_indices.size(); ++i) {
        if (i != 0) std::cout << ',';
        std::cout << profile.trimmed_run_indices[i];
    }
    std::cout << '\n';
}
