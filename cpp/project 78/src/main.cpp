#include "codec/byte_subset.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> candidate{0x02, 0x02, 0x05};
    const std::vector<std::uint8_t> available{0x01, 0x02, 0x02, 0x03, 0x05, 0x08};
    std::cout << "subset="
              << (byte_subset::is_subset_sorted(candidate, available) ? "true" : "false")
              << '\n';
    return 0;
}
