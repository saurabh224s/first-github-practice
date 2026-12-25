#include "codec/byte_window_frequency.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);
    const auto frequencies = codec::byte_frequency_in_window(index, 2, 8);

    std::cout << "window=[2,8)\n";
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        if (frequencies[value] != 0) {
            std::cout << "byte=0x" << std::uppercase << std::hex
                      << std::setw(2) << std::setfill('0') << value
                      << std::dec << " count=" << frequencies[value] << '\n';
        }
    }
    std::cout << "distinct=";
    std::size_t distinct = 0;
    for (const auto count : frequencies) {
        if (count != 0) ++distinct;
    }
    std::cout << distinct << '\n';
    return 0;
}
