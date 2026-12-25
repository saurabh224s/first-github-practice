#include "codec/byte_position_window.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 9> data{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(data);

    for (const auto value : {std::uint8_t{0x2A}, std::uint8_t{0xFF}, std::uint8_t{0x55}}) {
        const auto window = codec::position_window(index, value, 2, 8);
        const auto& positions = index.positions[value];
        std::cout << "byte=0x" << std::hex << std::uppercase << std::setw(2)
                  << std::setfill('0') << static_cast<unsigned int>(value) << std::dec
                  << " count=" << window.size() << " positions=";
        if (window.empty()) {
            std::cout << "none";
        } else {
            for (std::size_t i = window.first_index; i < window.one_past_last_index; ++i) {
                if (i != window.first_index) std::cout << ',';
                std::cout << positions[i];
            }
        }
        std::cout << '\n';
    }
}
