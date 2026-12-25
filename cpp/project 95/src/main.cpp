#include "codec/byte_window_entropy.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 8> input{
        0x41, 0x41, 0x42, 0x42, 0x43, 0x43, 0x44, 0x44};
    const auto index = codec::build_position_index(input);

    std::cout << std::fixed << std::setprecision(6)
              << "window=[0,8) entropy_bits_per_byte="
              << codec::byte_entropy_in_window(index, 0, input.size()) << '\n'
              << "window=[0,2) entropy_bits_per_byte="
              << codec::byte_entropy_in_window(index, 0, 2) << '\n'
              << "window=[0,4) entropy_bits_per_byte="
              << codec::byte_entropy_in_window(index, 0, 4) << '\n';
    return 0;
}
