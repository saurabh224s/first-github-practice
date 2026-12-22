#include "crc32kit/crc32.hpp"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: crc32kit <text>\n";
        return 2;
    }
    const std::string_view text{argv[1]};
    const auto* first = reinterpret_cast<const std::uint8_t*>(text.data());
    const auto checksum = crc32kit::compute({first, text.size()});
    std::cout << std::uppercase << std::hex << std::setw(8) << std::setfill('0')
              << checksum << '\n';
    return 0;
}
