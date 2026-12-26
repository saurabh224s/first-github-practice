#include "codec/byte_window_error_mad.hpp"

#include <array>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 8> actual{20,20,20,20,20,20,20,20};
    constexpr std::array<std::uint8_t, 8> predicted{20,21,19,20,22,20,20,50};
    const auto result = codec::byte_window_error_mad(actual, predicted);
    if (!result) {
        std::cerr << "invalid input\n";
        return 1;
    }
    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->residuals.size() << '\n'
              << "median=" << result->median << '\n'
              << "mad=" << result->median_absolute_deviation << '\n'
              << "robust_sigma=" << result->robust_sigma << '\n'
              << "lower_fence=" << result->lower_fence << '\n'
              << "upper_fence=" << result->upper_fence << '\n'
              << "outlier_count=" << result->outlier_count() << '\n';
    for (const auto index : result->outlier_indices)
        std::cout << "outlier_index=" << index
                  << " residual=" << result->residuals[index] << '\n';
}
