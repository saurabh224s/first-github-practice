#include "codec/byte_position_seek.hpp"

#include <array>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);

    const auto next = codec::next_position(index, 0x2A, 3);
    const auto previous = codec::previous_position(index, 0x2A, 8);
    const auto absent = codec::next_position(index, 0x55, 0);

    std::cout << "byte=0x2A next_from_3=";
    if (next) std::cout << *next; else std::cout << "none";
    std::cout << '\n' << "byte=0x2A previous_before_8=";
    if (previous) std::cout << *previous; else std::cout << "none";
    std::cout << '\n' << "byte=0x55 next_from_0=";
    if (absent) std::cout << *absent; else std::cout << "none";
    std::cout << '\n';
    return 0;
}
