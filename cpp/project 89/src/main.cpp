#include "codec/byte_position_select.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <utility>

int main() {
    constexpr std::array<std::uint8_t, 8> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF};
    const auto index = codec::build_position_index(input);

    for (const auto& [value, occurrence] :
         std::array<std::pair<std::uint8_t, std::size_t>, 4>{
             std::pair<std::uint8_t, std::size_t>{0x2A, 0},
             {0x2A, 2}, {0xFF, 1}, {0x55, 0}}) {
        const auto position = codec::select_position(index, value, occurrence);
        std::cout << "byte=0x" << std::hex << std::uppercase
                  << static_cast<unsigned int>(value) << std::dec
                  << " occurrence=" << occurrence << " position=";
        if (position) {
            std::cout << *position;
        } else {
            std::cout << "none";
        }
        std::cout << '\n';
    }
    return 0;
}
