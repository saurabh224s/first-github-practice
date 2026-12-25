#include "codec/byte_window_entropy.hpp"

#include <array>
#include <cmath>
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
bool near(double actual, double expected) {
    return std::abs(actual - expected) < 1e-9;
}
}

int main() {
    constexpr std::array<std::uint8_t, 8> uniform{
        0x41, 0x42, 0x43, 0x44, 0x41, 0x42, 0x43, 0x44};
    const auto index = codec::build_position_index(uniform);

    check(near(codec::byte_entropy_in_window(index, 0, 8), 2.0),
          "four equally likely byte values have entropy two bits");
    check(near(codec::byte_entropy_in_window(index, 0, 4), 2.0),
          "four-value prefix has entropy two bits");
    check(near(codec::byte_entropy_in_window(index, 0, 1), 0.0),
          "single observation has zero entropy");
    check(near(codec::byte_entropy_in_window(index, 0, 0), 0.0),
          "empty window has zero entropy");
    check(near(codec::byte_entropy_in_window(index, 4, 4), 0.0),
          "empty interior window has zero entropy");
    check(near(codec::byte_entropy_in_window(index, 7, 3), 0.0),
          "reversed window has zero entropy");
    check(near(codec::byte_entropy_in_window(index, 100, 200), 0.0),
          "window wholly beyond input has zero entropy");
    check(near(codec::byte_entropy_in_window(index, 0, 200), 2.0),
          "end beyond input safely includes all available input");

    constexpr std::array<std::uint8_t, 5> constant{
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    const auto constant_index = codec::build_position_index(constant);
    check(near(codec::byte_entropy_in_window(constant_index, 0, 5), 0.0),
          "constant byte sequence has zero entropy");
    check(near(codec::byte_entropy_in_window(constant_index, 1, 4), 0.0),
          "constant interior window has zero entropy");

    constexpr std::array<std::uint8_t, 4> binary{
        0x00, 0x00, 0xFF, 0xFF};
    const auto binary_index = codec::build_position_index(binary);
    check(near(codec::byte_entropy_in_window(binary_index, 0, 4), 1.0),
          "balanced binary distribution has one bit entropy");
    check(near(codec::byte_entropy_in_window(binary_index, 0, 2), 0.0),
          "single-symbol binary prefix has zero entropy");

    constexpr std::array<std::uint8_t, 4> skewed{
        0x10, 0x10, 0x10, 0x20};
    const auto skewed_index = codec::build_position_index(skewed);
    check(near(codec::byte_entropy_in_window(skewed_index, 0, 4),
               0.8112781244591328),
          "three-to-one distribution has expected entropy");

    constexpr std::array<std::uint8_t, 0> empty{};
    const auto empty_index = codec::build_position_index(empty);
    check(near(codec::byte_entropy_in_window(empty_index, 0, 10), 0.0),
          "empty input has zero entropy");

    constexpr std::array<std::uint8_t, 6> boundaries{
        0x00, 0x7F, 0x80, 0xFF, 0x00, 0xFF};
    const auto boundary_index = codec::build_position_index(boundaries);
    check(near(codec::byte_entropy_in_window(boundary_index, 0, 6),
               1.9182958340544896),
          "full byte-domain boundary values are counted as unsigned bytes");
    check(near(codec::byte_entropy_in_window(boundary_index, 1, 5),
               2.0),
          "half-open boundaries select the intended four-byte subrange");

    check(codec::byte_entropy_in_window(index, 0, 8) >= 0.0,
          "entropy is non-negative");
    check(codec::byte_entropy_in_window(index, 0, 8) <= 8.0,
          "entropy is bounded by eight bits per byte");

    std::cout << checks << " checks passed\n";
    return 0;
}
