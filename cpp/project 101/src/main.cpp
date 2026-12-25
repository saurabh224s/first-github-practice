#include "codec/byte_window_jarque_bera.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 4> bytes{0, 0, 0, 1};
    const auto index = codec::build_position_index(bytes);
    const auto result = codec::byte_jarque_bera_in_window(index, 0, bytes.size());
    if (!result) {
        std::cerr << "Jarque-Bera statistic is undefined for this window\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(6)
              << "count=" << result->count
              << " skewness=" << result->skewness
              << " excess_kurtosis=" << result->excess_kurtosis
              << " jarque_bera=" << result->statistic
              << " asymptotic_p_value=" << result->asymptotic_p_value
              << '\n';
    return 0;
}
