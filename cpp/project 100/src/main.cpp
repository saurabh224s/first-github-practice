#include "codec/byte_position_select.hpp"
#include "codec/byte_window_kurtosis.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 4> bytes{0, 0, 0, 1};
    const auto index = codec::build_position_index(bytes);
    const auto result =
        codec::byte_kurtosis_in_window(index, 0, bytes.size());

    if (!result) {
        std::cerr << "No values in selected window\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->count
              << " mean=" << result->mean
              << " population_variance=" << result->population_variance
              << " fourth_central_moment="
              << result->population_fourth_central_moment;
    if (result->standardized_excess_kurtosis) {
        std::cout << " excess_kurtosis="
                  << *result->standardized_excess_kurtosis;
    } else {
        std::cout << " excess_kurtosis=undefined";
    }
    std::cout << '\n';
}
