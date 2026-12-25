#include "codec/byte_membership.hpp"
#include <array>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 7> bytes{1, 2, 2, 5, 8, 13, 21};
    std::cout << std::boolalpha
              << "contains_5=" << byte_membership::contains_sorted(bytes, 5) << '\n'
              << "contains_7=" << byte_membership::contains_sorted(bytes, 7) << '\n';
}
