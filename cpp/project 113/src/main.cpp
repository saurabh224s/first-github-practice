#include "codec/byte_window_error_run_entropy.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> residuals{-2, -1, 3, -5, 5, 5, 5, 0, 0};
    const auto result = codec::analyze_error_run_entropy(residuals);
    std::cout << std::fixed << std::setprecision(6)
              << "observations=" << result.observation_count << '\n'
              << "runs=" << result.run_count << '\n'
              << "run_length_entropy_bits=" << result.shannon_entropy_bits << '\n'
              << "normalized_entropy=" << result.normalized_entropy << '\n';
    for (std::size_t length = 1; length < result.frequency_by_length.size(); ++length) {
        if (result.frequency_by_length[length] != 0)
            std::cout << "length_" << length << "_frequency="
                      << result.frequency_by_length[length] << '\n';
    }
}
