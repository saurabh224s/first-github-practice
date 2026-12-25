#include "codec/byte_index_map.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 8> values{0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF};
    const auto index = byte_index_map::build(values);

    for (const std::uint8_t key : {std::uint8_t{0x2A}, std::uint8_t{0xFF}, std::uint8_t{0x55}}) {
        const auto& stats = index[key];
        std::cout << "byte=0x" << std::hex << static_cast<unsigned int>(key) << std::dec
                  << " count=" << stats.frequency << " first=";
        if (stats.first_index) std::cout << *stats.first_index;
        else std::cout << "none";
        std::cout << " last=";
        if (stats.last_index) std::cout << *stats.last_index;
        else std::cout << "none";
        std::cout << '\n';
    }
}
