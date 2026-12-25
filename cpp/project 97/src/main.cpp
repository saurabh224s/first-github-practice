#include "codec/byte_position_select.hpp"
#include "codec/byte_window_quantile.hpp"
#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);
    std::cout << "window=[2,8) sorted_bytes=";
    for (std::size_t rank = 0; rank < 6; ++rank) {
        const auto value = codec::byte_quantile_in_window(index, 2, 8, rank);
        if (rank) std::cout << ',';
        if (value) std::cout << "0x" << std::uppercase << std::hex
            << std::setw(2) << std::setfill('0')
            << static_cast<unsigned int>(*value);
        else std::cout << "none";
    }
    std::cout << std::dec << '\n';
}
