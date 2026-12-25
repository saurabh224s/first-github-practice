#include "codec/byte_position_select.hpp"
#include "codec/byte_window_mode.hpp"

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
    constexpr std::array<std::uint8_t, 9> sample{
        0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF, 0x2A};
    const auto index = codec::build_position_index(sample);

    const auto window = codec::byte_mode_in_window(index, 2, 8);
    check(window.frequency == 2, "window maximum frequency is two");
    check(window.values == std::vector<std::uint8_t>({0x2A, 0xFF}),
          "all tied modes are returned in ascending byte order");

    const auto full = codec::byte_mode_in_window(index, 0, sample.size());
    check(full.frequency == 4, "full input maximum frequency is four");
    check(full.values == std::vector<std::uint8_t>({0x2A}),
          "single mode is returned when one value is most frequent");

    const auto singleton = codec::byte_mode_in_window(index, 6, 7);
    check(singleton.frequency == 1, "singleton window has frequency one");
    check(singleton.values == std::vector<std::uint8_t>({0x00}),
          "singleton window mode is its only byte");

    const auto prefix = codec::byte_mode_in_window(index, 0, 2);
    check(prefix.frequency == 1, "two distinct bytes each occur once");
    check(prefix.values == std::vector<std::uint8_t>({0x10, 0x2A}),
          "all tied singleton modes are returned");

    const auto empty = codec::byte_mode_in_window(index, 3, 3);
    check(empty.frequency == 0, "empty window has zero maximum frequency");
    check(empty.values.empty(), "empty window has no modes");

    const auto reversed = codec::byte_mode_in_window(index, 8, 2);
    check(reversed.frequency == 0, "reversed window has zero frequency");
    check(reversed.values.empty(), "reversed window has no modes");

    const auto beyond = codec::byte_mode_in_window(index, 100, 200);
    check(beyond.frequency == 0, "wholly out-of-range window is empty");
    check(beyond.values.empty(), "out-of-range window has no modes");

    const auto clamped = codec::byte_mode_in_window(index, 2, 200);
    check(clamped.frequency == 3, "oversized end includes available suffix");
    check(clamped.values == std::vector<std::uint8_t>({0x2A}),
          "clamped suffix has the expected mode");

    constexpr std::array<std::uint8_t, 6> all_distinct{
        0xFF, 0x00, 0x80, 0x01, 0x7F, 0x02};
    const auto distinct_index = codec::build_position_index(all_distinct);
    const auto all_tied = codec::byte_mode_in_window(
        distinct_index, 0, all_distinct.size());
    check(all_tied.frequency == 1, "all-distinct input has frequency one");
    check(all_tied.values == std::vector<std::uint8_t>(
              {0x00, 0x01, 0x02, 0x7F, 0x80, 0xFF}),
          "all-distinct modes use unsigned ascending order");

    constexpr std::array<std::uint8_t, 5> constant{
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    const auto constant_index = codec::build_position_index(constant);
    const auto repeated = codec::byte_mode_in_window(constant_index, 0, 5);
    check(repeated.frequency == 5, "constant input frequency equals its size");
    check(repeated.values == std::vector<std::uint8_t>({0xFF}),
          "constant input has one mode");

    constexpr std::array<std::uint8_t, 0> no_bytes{};
    const auto empty_index = codec::build_position_index(no_bytes);
    const auto no_result = codec::byte_mode_in_window(empty_index, 0, 10);
    check(no_result.frequency == 0, "empty input has zero maximum frequency");
    check(no_result.values.empty(), "empty input has no mode");

    constexpr std::array<std::uint8_t, 7> tied_groups{
        0x30, 0x20, 0x30, 0x10, 0x20, 0x10, 0x40};
    const auto tied_index = codec::build_position_index(tied_groups);
    const auto three_modes = codec::byte_mode_in_window(tied_index, 0, 6);
    check(three_modes.frequency == 2, "three-way tie has frequency two");
    check(three_modes.values == std::vector<std::uint8_t>(
              {0x10, 0x20, 0x30}),
          "three tied modes are all retained");

    std::cout << checks << " checks passed\n";
    return 0;
}
