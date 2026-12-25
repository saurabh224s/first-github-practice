#include "codec/byte_position_rank.hpp"

#include <array>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);

    std::cout << "byte=0x2A rank_before_5="
              << codec::rank_before(index, 0x2A, 5) << '\n';
    std::cout << "byte=0x2A rank_before_9="
              << codec::rank_before(index, 0x2A, 9) << '\n';
    std::cout << "byte=0xFF rank_in_[2,8)="
              << codec::rank_in_range(index, 0xFF, 2, 8) << '\n';
    std::cout << "byte=0x55 rank_before_9="
              << codec::rank_before(index, 0x55, 9) << '\n';
    return 0;
}
