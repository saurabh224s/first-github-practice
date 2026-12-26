#include "codec/byte_window_error_quantiles.hpp"
#include <array>
#include <iomanip>
#include <iostream>
#include <cstdint>
int main() {
    constexpr std::array<std::uint8_t,5> actual{10,20,30,40,50};
    constexpr std::array<std::uint8_t,5> predicted{12,18,33,39,53};
    const auto result = codec::byte_window_error_quantiles(actual,predicted);
    if (!result) return 1;
    std::cout << "count=" << result->count << '\n';
    for (const double p : {0.5,0.9,0.95,1.0}) {
        const auto q = result->quantile(p);
        std::cout << "q" << std::fixed << std::setprecision(2) << p << '=' << *q << '\n';
    }
    return 0;
}
