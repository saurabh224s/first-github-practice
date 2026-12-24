#include "select/byte_kth.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> values{12, 4, 9, 9, 1, 255, 33};
    constexpr std::size_t k = 2;
    const auto result = byte_kth::kth_largest(values, k);

    if (!result) {
        std::cerr << "No element exists at the requested rank.\n";
        return 1;
    }

    std::cout << k << "nd-largest=" << static_cast<unsigned>(*result) << '\n';
    return 0;
}
