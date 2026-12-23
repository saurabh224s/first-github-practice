#include "bitstream/bit_stream.hpp"

#include <iomanip>
#include <iostream>

int main() {
    bitstream::BitWriter writer;
    writer.write_bits(5, 3);
    writer.write_bits(3, 2);
    writer.write_bits(0xA5, 8);

    std::cout << "bits=" << writer.bit_size() << " bytes=";
    for (const auto byte : writer.bytes())
        std::cout << std::hex << std::uppercase << std::setw(2)
                  << std::setfill('0') << static_cast<unsigned>(byte) << ' ';
    std::cout << '\n';
    return 0;
}
