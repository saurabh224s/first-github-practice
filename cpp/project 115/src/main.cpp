#include "codec/byte_window_error_run_magnitude_correlation.hpp"
#include <iomanip>
#include <iostream>
#include <vector>
int main() {
    const std::vector<int> residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto result = codec::analyze_error_run_magnitude_correlation(residuals);
    std::cout << "observations=" << result.observation_count << '\n'
              << "runs=" << result.run_count << '\n'
              << "defined=" << std::boolalpha << result.defined << '\n'
              << "run_length_mean_magnitude_correlation=" << std::fixed << std::setprecision(6)
              << result.coefficient << '\n';
}
