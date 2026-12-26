#include "codec/byte_window_correlation.hpp"

#include <array>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 5> left{10, 20, 30, 40, 50};
    constexpr std::array<std::uint8_t, 5> right{15, 25, 35, 45, 55};
    const auto result = codec::byte_window_correlation(left, right);
    if (!result) {
        std::cerr << "Correlation requires equal-sized inputs with at least two values\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->count
              << " left_mean=" << result->left_mean
              << " right_mean=" << result->right_mean
              << " population_covariance=" << result->population_covariance;
    if (result->pearson_correlation) {
        std::cout << " pearson_correlation=" << *result->pearson_correlation;
    } else {
        std::cout << " pearson_correlation=undefined";
    }
    std::cout << '\n';
}
