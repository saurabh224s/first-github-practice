#include "codec/byte_distinct_window.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <utility>

int main() {
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);

    for (const auto& [begin, end] :
         {std::pair<std::size_t, std::size_t>{2, 8}, {0, 9}, {4, 4}}) {
        const auto values = codec::distinct_bytes_in_window(index, begin, end);
        std::cout << "window=[" << begin << ',' << end << ") distinct="
                  << values.size() << " bytes=";
        if (values.empty()) {
            std::cout << "none";
        } else {
            for (std::size_t i = 0; i < values.size(); ++i) {
                if (i != 0) std::cout << ',';
                std::cout << "0x" << std::uppercase << std::hex
                          << std::setw(2) << std::setfill('0')
                          << static_cast<unsigned int>(values[i]) << std::dec;
            }
        }
        std::cout << '\n';
    }
    return 0;
}
