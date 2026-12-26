#include "codec/byte_window_error_run_stats.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 8> actual{20,20,20,20,20,20,20,20};
    constexpr std::array<std::uint8_t, 8> predicted{18,19,23,15,25,25,25,50};
    const auto stats = codec::byte_window_error_run_stats(actual, predicted);
    if (!stats) return 1;
    std::cout << "observations=" << stats->observation_count << '\n'
              << "runs=" << stats->run_count << '\n'
              << "negative_runs=" << stats->runs_by_sign[0] << '\n'
              << "zero_runs=" << stats->runs_by_sign[1] << '\n'
              << "positive_runs=" << stats->runs_by_sign[2] << '\n'
              << "longest_run=" << stats->longest_run << '\n'
              << std::fixed << std::setprecision(2)
              << "mean_run_length=" << stats->mean_run_length << '\n'
              << "max_absolute_residual=" << stats->max_absolute_residual << '\n';
}
