#include "codec/byte_lower_bound.hpp"

#include <array>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 7> values{1, 2, 2, 5, 8, 13, 21};
    const auto index = byte_lower_bound::find(values, 4);
    std::cout << "lower_bound_index=" << index << '\n';
    return 0;
}
