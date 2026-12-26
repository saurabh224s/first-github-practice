#include "codec/byte_window_error_run_autocorrelation.hpp"
#include <iomanip>
#include <iostream>
#include <vector>
int main() {
    const std::vector<int> residuals{-2, -1, 3, -5, -5, 6, 6, 6, 0, 7, 7};
    const auto result = codec::analyze_error_run_autocorrelation(residuals, 1);
    std::cout << "observations=" << result.observation_count << '\n'
              << "runs=" << result.run_count << '\n'
              << "lag=" << result.lag << '\n'
              << "defined=" << (result.defined ? "true" : "false") << '\n';
    if (result.defined)
        std::cout << std::fixed << std::setprecision(6)
                  << "correlation=" << result.coefficient << '\n';
}
