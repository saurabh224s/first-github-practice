#include "crc32kit/crc32.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>

int main() {
    int failures = 0;
    const auto check = [&](bool ok, std::string_view name) {
        if (!ok) { std::cerr << "FAIL: " << name << '\n'; ++failures; }
    };
    constexpr std::array<std::uint8_t, 9> known{
        '1','2','3','4','5','6','7','8','9'
    };
    constexpr std::array<std::uint8_t, 0> empty{};
    constexpr std::array<std::uint8_t, 4> binary{0x00, 0x01, 0x80, 0xFF};
    check(crc32kit::compute(known) == 0xCBF43926U, "ISO-HDLC known vector");
    check(crc32kit::compute(empty) == 0x00000000U, "empty input");
    check(crc32kit::compute(binary) == 0xCCB4EિતE5U, "binary bytes");
    check(crc32kit::compute(known) == crc32kit::compute(known), "deterministic result");
    if (failures == 0) std::cout << "4 checks passed\n";
    return failures == 0 ? 0 : 1;
}
