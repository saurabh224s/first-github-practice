#include "codec/byte_position_seek.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {
int checks = 0;
void check(bool condition, std::string_view message) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
}

int main() {
    constexpr std::array<std::uint8_t, 9> data{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(data);

    check(codec::next_position(index, 0x2A, 0) == 0, "next includes exact starting position");
    check(codec::next_position(index, 0x2A, 1) == 2, "next skips earlier occurrence");
    check(codec::next_position(index, 0x2A, 3) == 5, "next finds later occurrence");
    check(codec::next_position(index, 0x2A, 6) == 8, "next finds final occurrence");
    check(codec::next_position(index, 0x2A, 9) == std::nullopt, "next at sequence end");
    check(codec::next_position(index, 0x2A, 100) == std::nullopt, "next beyond sequence");
    check(codec::next_position(index, 0x10, 0) == 1, "next other byte");
    check(codec::next_position(index, 0x55, 0) == std::nullopt, "next absent byte");
    check(codec::next_position(index, 0x00, 0) == 6, "next zero byte");
    check(codec::next_position(index, 0xFF, 0) == 3, "next maximum byte");

    check(codec::previous_position(index, 0x2A, 0) == std::nullopt, "previous before beginning");
    check(codec::previous_position(index, 0x2A, 1) == 0, "previous strictly before boundary");
    check(codec::previous_position(index, 0x2A, 2) == 0, "previous excludes exact boundary");
    check(codec::previous_position(index, 0x2A, 3) == 2, "previous finds nearest earlier occurrence");
    check(codec::previous_position(index, 0x2A, 9) == 8, "previous at sequence length");
    check(codec::previous_position(index, 0x2A, 100) == 8, "previous beyond sequence");
    check(codec::previous_position(index, 0x10, 9) == 4, "previous other byte");
    check(codec::previous_position(index, 0x55, 9) == std::nullopt, "previous absent byte");
    check(codec::previous_position(index, 0x00, 9) == 6, "previous zero byte");
    check(codec::previous_position(index, 0xFF, 8) == 7, "previous maximum byte");

    constexpr std::array<std::uint8_t, 0> empty{};
    const auto empty_index = codec::build_position_index(empty);
    check(codec::next_position(empty_index, 0, 0) == std::nullopt, "next empty input");
    check(codec::previous_position(empty_index, 0, 10) == std::nullopt, "previous empty input");

    std::cout << checks << " checks passed\n";
    return 0;
}
