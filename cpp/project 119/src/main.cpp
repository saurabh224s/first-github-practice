#include "codec/byte_window_error_run_magnitude_winsorization.hpp"
#include <array>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto result = codec::winsorize_error_run_magnitudes(residuals);
    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << result.observation_count << '\n'
              << "runs=" << result.run_count << '\n'
              << "q1=" << result.first_quartile << '\n'
              << "q3=" << result.third_quartile << '\n'
              << "lower_fence=" << result.lower_fence << '\n'
              << "upper_fence=" << result.upper_fence << '\n'
              << "original_mean=" << result.original_mean_of_run_means << '\n'
              << "winsorized_mean=" << result.winsorized_mean_of_run_means << '\n'
              << "upper_clamped=" << result.upper_clamped_count << '\n';
    for (std::size_t i = 0; i < result.runs.size(); ++i) {
        const auto& run = result.runs[i];
        std::cout << "run[" << i << "] start=" << run.start_index
                  << " length=" << run.length
                  << " original=" << run.original_mean_absolute_magnitude
                  << " adjusted=" << run.winsorized_mean_absolute_magnitude
                  << " clamped=" << (run.was_clamped ? "true" : "false") << '\n';
    }
}
