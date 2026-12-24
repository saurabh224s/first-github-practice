#include "stats/byte_entropy.hpp"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> sample{0, 0, 1, 1};
    std::cout << "entropy=" << std::fixed << std::setprecision(1)
              << byte_entropy::bits_per_byte(sample) << " bits/byte\n";
}
