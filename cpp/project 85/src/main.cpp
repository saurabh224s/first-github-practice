#include "codec/byte_binary_search.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> values{1, 2, 2, 2, 5, 8};
    const auto result = byte_binary_search::find_first(values, 2);
    if (result) {
        std::cout << "found=true index=" << *result << '\n';
    } else {
        std::cout << "found=false\n";
    }
}
