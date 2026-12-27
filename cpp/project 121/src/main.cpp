#include "codec/byte_window_error_run_magnitude_huber_mean.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto result = codec::huber_mean_of_error_run_magnitudes(residuals, 1.5L);
    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << result.observation_count << '\n'
              << "runs=" << result.runs.size() << '\n'
              << "delta=" << result.delta << '\n'
              << "arithmetic_mean=" << result.arithmetic_mean_of_run_means << '\n'
              << "huber_mean=" << result.huber_mean_of_run_means << '\n'
              << "iterations=" << result.iterations << '\n';
}
