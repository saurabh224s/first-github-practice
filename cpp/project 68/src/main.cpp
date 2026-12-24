#include "stats/byte_frequency.hpp"
#include <cstdint>
#include <iostream>
#include <vector>
int main() {
    const std::vector<std::uint8_t> sample{0, 1, 1, 2, 2, 2, 255};
    const auto histogram = byte_frequency::count(sample);
    std::cout << "byte 0=" << histogram[0]
              << " byte 1=" << histogram[1]
              << " byte 2=" << histogram[2]
              << " byte 255=" << histogram[255] << '\n';
}
