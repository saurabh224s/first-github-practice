#include "codec/byte_window_error_histogram.hpp"
#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 5> actual{10, 20, 30, 40, 50};
    constexpr std::array<std::uint8_t, 5> predicted{12, 18, 33, 39, 53};
    const auto histogram = codec::byte_window_error_histogram(actual, predicted);
    if (!histogram) return 1;
    std::cout << "count=" << histogram->count << '\n';
    std::cout << "error=-2 frequency=" << histogram->frequency(-2) << '\n';
    std::cout << "error=-1 frequency=" << histogram->frequency(-1) << '\n';
    std::cout << "error=+2 frequency=" << histogram->frequency(2) << '\n';
    std::cout << "error=+3 frequency=" << histogram->frequency(3) << '\n';
    return 0;
}
