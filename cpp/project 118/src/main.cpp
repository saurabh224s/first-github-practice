#include "codec/byte_window_error_run_magnitude_outliers.hpp"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> residuals{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto result = codec::analyze_error_run_magnitude_outliers(residuals);
    std::cout << std::fixed << std::setprecision(3)
              << "observations=" << result.observation_count << '\n'
              << "runs=" << result.run_count << '\n'
              << "q1=" << result.first_quartile << '\n'
              << "q3=" << result.third_quartile << '\n'
              << "iqr=" << result.interquartile_range << '\n'
              << "lower_fence=" << result.lower_fence << '\n'
              << "upper_fence=" << result.upper_fence << '\n'
              << "outlier_runs=";
    if (result.outlier_run_indices.empty()) std::cout << "none";
    else for (std::size_t i = 0; i < result.outlier_run_indices.size(); ++i)
        std::cout << (i == 0 ? "" : ",") << result.outlier_run_indices[i];
    std::cout << '\n';
    return 0;
}
