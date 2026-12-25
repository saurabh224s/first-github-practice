#include "codec/byte_window_frequency.hpp"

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
    constexpr std::array<std::uint8_t, 9> input{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(input);

    const auto full = codec::byte_frequency_in_window(index, 0, 9);
    check(full[0x2A] == 4, "full range counts repeated byte");
    check(full[0x10] == 2, "full range counts second byte");
    check(full[0xFF] == 2, "full range counts high byte");
    check(full[0x00] == 1, "full range counts zero byte");
    check(full[0x55] == 0, "absent byte has zero count");

    const auto middle = codec::byte_frequency_in_window(index, 2, 8);
    check(middle[0x2A] == 2, "middle range repeated byte count");
    check(middle[0x10] == 1, "middle range second byte count");
    check(middle[0xFF] == 2, "middle range high byte count");
    check(middle[0x00] == 1, "middle range zero byte count");
    check(middle[0x55] == 0, "middle range absent byte");

    const auto exact = codec::byte_frequency_in_window(index, 2, 6);
    check(exact[0x2A] == 2, "inclusive start and exclusive end");
    check(exact[0xFF] == 1, "exclusive end excludes position six");

    const auto one = codec::byte_frequency_in_window(index, 3, 4);
    check(one[0xFF] == 1, "single-position range");
    check(one[0x2A] == 0, "single-position excludes other values");

    const auto empty = codec::byte_frequency_in_window(index, 4, 4);
    check(empty[0x2A] == 0 && empty[0x10] == 0, "empty range is all zero");
    const auto reversed = codec::byte_frequency_in_window(index, 8, 2);
    check(reversed[0xFF] == 0, "reversed range is all zero");

    const auto beyond = codec::byte_frequency_in_window(index, 100, 200);
    check(beyond[0x2A] == 0, "range beyond input is all zero");
    const auto extended = codec::byte_frequency_in_window(index, 0, 200);
    check(extended[0x2A] == 4, "end beyond input is safely clamped by search");
    check(extended[0xFF] == 2, "extended end includes remaining bytes");

    constexpr std::array<std::uint8_t, 0> no_input{};
    const auto empty_index = codec::build_position_index(no_input);
    const auto empty_histogram = codec::byte_frequency_in_window(empty_index, 0, 10);
    check(empty_histogram[0] == 0 && empty_histogram[255] == 0, "empty input index");

    constexpr std::array<std::uint8_t, 4> boundaries{0x00, 0x7F, 0x80, 0xFF};
    const auto boundary_index = codec::build_position_index(boundaries);
    const auto boundary_histogram = codec::byte_frequency_in_window(boundary_index, 0, 4);
    check(boundary_histogram[0x00] == 1, "zero boundary byte");
    check(boundary_histogram[0x7F] == 1, "ASCII boundary byte");
    check(boundary_histogram[0x80] == 1, "high-bit boundary byte");
    check(boundary_histogram[0xFF] == 1, "maximum byte");

    std::size_t total = 0;
    for (const auto count : full) total += count;
    check(total == input.size(), "histogram total equals input length");

    std::cout << checks << " checks passed\n";
    return 0;
}
