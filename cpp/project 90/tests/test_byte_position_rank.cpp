#include "codec/byte_position_rank.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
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
    constexpr std::array<std::uint8_t, 9> data{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(data);

    check(codec::rank_before(index, 0x2A, 0) == 0, "empty prefix");
    check(codec::rank_before(index, 0x2A, 1) == 1, "first position excluded at boundary");
    check(codec::rank_before(index, 0x2A, 2) == 1, "prefix before second match");
    check(codec::rank_before(index, 0x2A, 3) == 2, "prefix includes second match");
    check(codec::rank_before(index, 0x2A, 6) == 3, "prefix includes third match");
    check(codec::rank_before(index, 0x2A, 9) == 4, "full sequence");
    check(codec::rank_before(index, 0x2A, 100) == 4, "boundary beyond sequence");
    check(codec::rank_before(index, 0x10, 9) == 2, "other byte");
    check(codec::rank_before(index, 0x55, 9) == 0, "absent byte");
    check(codec::rank_before(index, 0x00, 9) == 1, "zero byte");
    check(codec::rank_before(index, 0xFF, 9) == 2, "maximum byte");

    check(codec::rank_in_range(index, 0x2A, 0, 9) == 4, "whole range");
    check(codec::rank_in_range(index, 0x2A, 1, 6) == 2, "middle half-open range");
    check(codec::rank_in_range(index, 0x2A, 2, 5) == 1, "range with one match");
    check(codec::rank_in_range(index, 0x2A, 3, 3) == 0, "empty range");
    check(codec::rank_in_range(index, 0xFF, 4, 8) == 1, "range for another byte");
    check(codec::rank_in_range(index, 0x55, 0, 9) == 0, "absent value range");

    bool rejected = false;
    try {
        (void)codec::rank_in_range(index, 0x2A, 8, 2);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    check(rejected, "reversed range rejected");

    constexpr std::array<std::uint8_t, 0> empty{};
    const auto empty_index = codec::build_position_index(empty);
    check(codec::rank_before(empty_index, 0, 10) == 0, "empty input");
    check(codec::rank_in_range(empty_index, 0, 0, 10) == 0, "empty input range");

    std::cout << checks << " checks passed\n";
    return 0;
}
