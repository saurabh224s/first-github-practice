#include "codec/byte_positions.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \\
    std::cerr << "FAIL line " << __LINE__ << ": " #condition "\\n"; return 1; \\
} } while (false)
}

int main() {
    {
        const std::vector<std::uint8_t> empty;
        const auto index = byte_positions::build(empty);
        CHECK(index.size() == 256);
        CHECK(byte_positions::find(index, 0).empty());
        CHECK(byte_positions::find(index, 255).empty());
    }
    {
        constexpr std::array<std::uint8_t, 8> values{
            0x2A, 0x10, 0x2A, 0xFF, 0x10, 0x2A, 0x00, 0xFF};
        const auto original = values;
        const auto index = byte_positions::build(values);
        CHECK(byte_positions::find(index, 0x2A) == std::vector<std::size_t>({0, 2, 5}));
        CHECK(byte_positions::find(index, 0x10) == std::vector<std::size_t>({1, 4}));
        CHECK(byte_positions::find(index, 0xFF) == std::vector<std::size_t>({3, 7}));
        CHECK(byte_positions::find(index, 0x00) == std::vector<std::size_t>({6}));
        CHECK(byte_positions::find(index, 0x55).empty());
        CHECK(values == original);
    }
    {
        constexpr std::array<std::uint8_t, 1> values{255};
        const auto index = byte_positions::build(values);
        CHECK(byte_positions::find(index, 255) == std::vector<std::size_t>({0}));
    }
    {
        constexpr std::array<std::uint8_t, 5> values{7, 7, 7, 7, 7};
        const auto index = byte_positions::build(values);
        CHECK(byte_positions::find(index, 7) == std::vector<std::size_t>({0, 1, 2, 3, 4}));
        CHECK(byte_positions::find(index, 6).empty());
    }
    {
        const std::vector<std::uint8_t> values{1, 2, 3, 1, 2, 3};
        const auto index = byte_positions::build(std::span<const std::uint8_t>(values));
        CHECK(byte_positions::find(index, 1).size() == 2);
        CHECK(byte_positions::find(index, 2).front() == 1);
        CHECK(byte_positions::find(index, 3).back() == 5);
    }
    std::cout << checks << " checks passed\\n";
}
