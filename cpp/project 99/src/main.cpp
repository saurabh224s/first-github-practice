#include "codec/byte_position_select.hpp"
#include "codec/byte_window_skewness.hpp"
#include <array>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 4> bytes{0, 0, 0, 1};
    const auto index = codec::build_position_index(bytes);
    const auto result = codec::byte_skewness_in_window(index, 0, bytes.size());
    if (!result) { std::cerr << "No values in selected window\n"; return 1; }
    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->count << " mean=" << result->mean
              << " population_variance=" << result->population_variance
              << " third_central_moment=" << result->population_third_central_moment;
    if (result->standardized_skewness)
        std::cout << " skewness=" << *result->standardized_skewness;
    else
        std::cout << " skewness=undefined";
    std::cout << '\n';
}
