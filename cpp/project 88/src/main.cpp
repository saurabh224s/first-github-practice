#include "codec/byte_positions.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 8> values{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF};
    const auto index = byte_positions::build(values);

    for (const std::uint8_t value : {std::uint8_t{0x2A}, std::uint8_t{0xFF},
                                     std::uint8_t{0x55}}) {
        const auto& positions = byte_positions::find(index, value);
        std::cout << "byte=0x" << std::hex << std::uppercase
                  << std::setw(2) << std::setfill('0')
                  << static_cast<unsigned int>(value) << std::dec
                  << " count=" << positions.size() << " positions=";
        if (positions.empty()) {
            std::cout << "none";
        } else {
            for (std::size_t i = 0; i < positions.size(); ++i) {
                if (i != 0) std::cout << ',';
                std::cout << positions[i];
            }
        }
        std::cout << '\n';
    }
}
