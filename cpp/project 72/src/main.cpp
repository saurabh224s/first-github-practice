#include "codec/byte_unique.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> input{4, 4, 9, 4, 2, 9, 255, 0};
    const auto unique = byte_unique::preserve_first(input);

    std::cout << "input=" << input.size()
              << " unique=" << unique.size()
              << " bytes=";
    for (std::size_t i = 0; i < unique.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << std::hex << std::uppercase << std::setw(2)
                  << std::setfill('0')
                  << static_cast<unsigned>(unique[i]);
    }
    std::cout << '\n';
}
