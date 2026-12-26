#include "codec/byte_window_linear_regression.hpp"

#include <array>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 5> predictor{10, 20, 30, 40, 50};
    constexpr std::array<std::uint8_t, 5> response{15, 25, 35, 45, 55};
    const auto result =
        codec::byte_window_linear_regression(predictor, response);
    if (!result) {
        std::cerr << "Regression requires equal-sized inputs, at least two "
                     "pairs, and a non-constant predictor\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->count
              << " predictor_mean=" << result->predictor_mean
              << " response_mean=" << result->response_mean
              << " slope=" << result->slope
              << " intercept=" << result->intercept
              << " population_covariance=" << result->population_covariance;
    if (result->coefficient_of_determination) {
        std::cout << " r_squared=" << *result->coefficient_of_determination;
    } else {
        std::cout << " r_squared=undefined";
    }
    std::cout << '\n';
}
