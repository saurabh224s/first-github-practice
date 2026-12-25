#include "codec/byte_upper_bound.hpp"

#include <array>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 7> values{1, 2, 2, 5, 8, 13, 21};
    constexpr std::uint8_t target = 2;
    const auto index = byte_upper_bound::find(values, target);
    std::cout << "upper_bound_index=" << index << '\n';
    return 0;
}
