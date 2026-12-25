#include "codec/byte_distinct_window.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string_view>
#include <vector>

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
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);

    check(codec::distinct_bytes_in_window(index, 0, 9) ==
          std::vector<std::uint8_t>({0x00, 0x10, 0x2A, 0xFF}), "full window sorted unique values");
    check(codec::distinct_bytes_in_window(index, 2, 8) ==
          std::vector<std::uint8_t>({0x00, 0x10, 0x2A, 0xFF}), "middle window values");
    check(codec::distinct_bytes_in_window(index, 2, 6) ==
          std::vector<std::uint8_t>({0x10, 0x2A, 0xFF}), "exclude end boundary");
    check(codec::distinct_bytes_in_window(index, 3, 4) ==
          std::vector<std::uint8_t>({0xFF}), "single-position window");
    check(codec::distinct_bytes_in_window(index, 0, 1) ==
          std::vector<std::uint8_t>({0x2A}), "first position");
    check(codec::distinct_bytes_in_window(index, 8, 9) ==
          std::vector<std::uint8_t>({0x2A}), "last position");
    check(codec::distinct_bytes_in_window(index, 4, 4).empty(), "empty window");
    check(codec::distinct_bytes_in_window(index, 8, 2).empty(), "reversed window");
    check(codec::distinct_bytes_in_window(index, 100, 200).empty(), "window beyond input");
    check(codec::distinct_bytes_in_window(index, 0, 200) ==
          std::vector<std::uint8_t>({0x00, 0x10, 0x2A, 0xFF}), "end beyond input");
    check(codec::distinct_bytes_in_window(index, 0, 0).empty(), "zero-length origin window");

    constexpr std::array<std::uint8_t, 0> no_input{};
    const auto empty_index = codec::build_position_index(no_input);
    check(codec::distinct_bytes_in_window(empty_index, 0, 10).empty(), "empty input index");

    constexpr std::array<std::uint8_t, 4> all_values{0x00, 0xFF, 0x80, 0x7F};
    const auto all_index = codec::build_position_index(all_values);
    check(codec::distinct_bytes_in_window(all_index, 0, 4) ==
          std::vector<std::uint8_t>({0x00, 0x7F, 0x80, 0xFF}), "unsigned ordering across byte boundaries");
    check(codec::distinct_bytes_in_window(all_index, 1, 3) ==
          std::vector<std::uint8_t>({0x80, 0xFF}), "subrange high bytes");
    check(codec::distinct_bytes_in_window(all_index, 0, 1).size() == 1, "one distinct value");
    check(codec::distinct_bytes_in_window(all_index, 3, 4) ==
          std::vector<std::uint8_t>({0x7F}), "final one-byte window");

    std::cout << checks << " checks passed\n";
    return 0;
}
