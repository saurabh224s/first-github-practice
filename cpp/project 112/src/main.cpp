#include "codec/byte_window_error_run_distribution.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> residuals{-2, -1, 3, -5, 5, 5, 5, 0, 0};
    const auto stats = codec::analyze_error_run_distribution(residuals);

    std::cout << std::fixed << std::setprecision(2)
              << "observations=" << stats.observation_count << '\n'
              << "runs=" << stats.run_count << '\n'
              << "shortest_run=" << stats.shortest_run << '\n'
              << "longest_run=" << stats.longest_run << '\n'
              << "mean_run_length=" << stats.mean_run_length << '\n'
              << "median_run_length=" << stats.median_run_length << '\n';
    for (std::size_t length = 1;
         length < stats.frequency_by_length.size(); ++length) {
        if (stats.frequency_by_length[length] != 0) {
            std::cout << "length_" << length << "_frequency="
                      << stats.frequency_by_length[length] << '\n';
        }
    }
}
