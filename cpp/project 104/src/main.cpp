#include "codec/byte_window_regression_diagnostics.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 5> actual{10, 20, 30, 40, 50};
    constexpr std::array<std::uint8_t, 5> predicted{12, 18, 33, 39, 53};
    const auto result = codec::byte_window_regression_diagnostics(actual, predicted);
    if (!result) { std::cerr << "Expected equal, non-empty byte sequences\n"; return 1; }
    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->count
              << " mean_error=" << result->mean_error
              << " mae=" << result->mean_absolute_error
              << " mse=" << result->mean_squared_error
              << " rmse=" << result->root_mean_squared_error
              << " max_absolute_error="
              << static_cast<unsigned>(result->maximum_absolute_error) << '\n';
}
