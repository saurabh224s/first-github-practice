#include "codec/byte_equal_range.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> values{1, 2, 2, 2, 5, 8};
    const auto range = byte_equal_range::find(values, 2);

    std::cout << "equal_range=[" << range.first << ", " << range.last
              << ") count=" << range.size() << '\n';
}
