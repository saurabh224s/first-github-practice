#include "codec/byte_position_select.hpp"
#include "codec/byte_window_mode.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);
    const auto result = codec::byte_mode_in_window(index, 2, 8);

    std::cout << "window=[2,8) max_frequency=" << result.frequency
              << " modes=";
    for (std::size_t i = 0; i < result.values.size(); ++i) {
        if (i != 0) {
            std::cout << ',';
        }
        std::cout << "0x" << std::uppercase << std::hex
                  << std::setw(2) << std::setfill('0')
                  << static_cast<unsigned int>(result.values[i]);
    }
    if (result.values.empty()) {
        std::cout << "none";
    }
    std::cout << std::dec << '\n';
    return 0;
}
