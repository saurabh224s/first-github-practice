#include "codec/byte_position_window.hpp"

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

    const auto all = codec::position_window(index, 0x2A, 0, data.size());
    check(all.first_index == 0 && all.one_past_last_index == 4, "all occurrences");
    check(all.size() == 4 && !all.empty(), "all count");

    const auto middle = codec::position_window(index, 0x2A, 2, 8);
    check(middle.first_index == 1 && middle.one_past_last_index == 3, "middle index range");
    check(middle.size() == 2, "middle count");
    check(index.positions[0x2A][middle.first_index] == 2, "middle first input offset");
    check(index.positions[0x2A][middle.one_past_last_index - 1] == 5, "middle last input offset");

    const auto exact = codec::position_window(index, 0x2A, 2, 6);
    check(exact.size() == 2, "inclusive begin and exclusive end");
    check(index.positions[0x2A][exact.one_past_last_index - 1] == 5, "exclude end boundary");

    const auto one = codec::position_window(index, 0xFF, 3, 4);
    check(one.size() == 1, "single exact occurrence");
    check(index.positions[0xFF][one.first_index] == 3, "single position");

    const auto absent = codec::position_window(index, 0x55, 0, 9);
    check(absent.empty() && absent.size() == 0, "absent byte");
    const auto outside = codec::position_window(index, 0x2A, 9, 20);
    check(outside.empty(), "window after final occurrence");
    const auto before = codec::position_window(index, 0x2A, 0, 1);
    check(before.size() == 1, "window before later occurrences");

    const auto empty = codec::position_window(index, 0x2A, 4, 4);
    check(empty.empty(), "empty range");
    const auto reversed = codec::position_window(index, 0x2A, 8, 2);
    check(reversed.empty(), "reversed range is empty");
    const auto beyond = codec::position_window(index, 0x2A, 100, 200);
    check(beyond.empty(), "range beyond input");

    constexpr std::array<std::uint8_t, 0> no_data{};
    const auto empty_index = codec::build_position_index(no_data);
    check(codec::position_window(empty_index, 0, 0, 0).empty(), "empty input");

    std::cout << checks << " checks passed\n";
    return 0;
}
