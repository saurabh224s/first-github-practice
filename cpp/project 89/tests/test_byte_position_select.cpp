#include "codec/byte_position_select.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <span>
#include <string_view>

namespace {
int checks = 0;
void check(const bool condition, const std::string_view message) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
}

int main() {
    constexpr std::array<std::uint8_t, 8> data{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF};
    const auto index = codec::build_position_index(data);

    check(codec::select_position(index, 0x2A, 0) == 0, "first occurrence");
    check(codec::select_position(index, 0x2A, 1) == 2, "middle occurrence");
    check(codec::select_position(index, 0x2A, 2) == 5, "last occurrence");
    check(!codec::select_position(index, 0x2A, 3), "past final occurrence");
    check(codec::select_position(index, 0x10, 0) == 1, "other byte first");
    check(codec::select_position(index, 0x10, 1) == 4, "other byte second");
    check(!codec::select_position(index, 0x55, 0), "absent byte");
    check(codec::select_position(index, 0x00, 0) == 6, "zero byte");
    check(codec::select_position(index, 0xFF, 1) == 7, "maximum byte");
    check(!codec::select_position(index, 0xFF, 2), "maximum byte out of range");

    constexpr std::array<std::uint8_t, 0> empty{};
    const auto empty_index = codec::build_position_index(empty);
    check(!codec::select_position(empty_index, 0, 0), "empty input");

    constexpr std::array<std::uint8_t, 1> singleton{0x7F};
    const auto singleton_index = codec::build_position_index(singleton);
    check(codec::select_position(singleton_index, 0x7F, 0) == 0,
          "singleton input");
    check(!codec::select_position(singleton_index, 0x7F, 1),
          "singleton out of range");

    constexpr std::array<std::uint8_t, 4> repeated{7, 7, 7, 7};
    const auto repeated_index = codec::build_position_index(repeated);
    check(codec::select_position(repeated_index, 7, 3) == 3,
          "all positions retained");
    check(!codec::select_position(repeated_index, 7, 4),
          "repeated value boundary");

    std::cout << checks << " checks passed\n";
    return 0;
}
