#include "codec/byte_position_select.hpp"
#include "codec/byte_window_moments.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 8> bytes{
        10, 20, 10, 20, 30, 30, 30, 10};
    const auto index = codec::build_position_index(bytes);
    const auto result = codec::byte_moments_in_window(index, 0, bytes.size());
    if (!result) {
        std::cerr << "No values in selected window\n";
        return 1;
    }
    std::cout << std::fixed << std::setprecision(4)
              << "count=" << result->count
              << " mean=" << result->mean
              << " population_variance=" << result->population_variance
              << " population_stddev=" << result->population_standard_deviation
              << '\n';
}
