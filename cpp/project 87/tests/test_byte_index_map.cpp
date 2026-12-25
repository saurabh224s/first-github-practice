#include "codec/byte_index_map.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

namespace {
int checks = 0;
#define CHECK(...) do { ++checks; if (!(__VA_ARGS__)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #__VA_ARGS__ << '\n'; return 1; } \
} while (false)
}

int main() {
    using byte_index_map::ByteStats;
    using byte_index_map::build;

    const auto empty = build(std::span<const std::uint8_t>{});
    CHECK(empty.size() == 256);
    CHECK(empty[0].frequency == 0);
    CHECK(!empty[0].first_index);
    CHECK(!empty[0].last_index);
    CHECK(empty[255].frequency == 0);

    const std::vector<std::uint8_t> values{7, 2, 7, 255, 2, 7, 0, 255};
    const auto index = build(values);
    CHECK(index[7].frequency == 3);
    CHECK(index[7].first_index == std::optional<std::size_t>{0});
    CHECK(index[7].last_index == std::optional<std::size_t>{5});
    CHECK(index[2].frequency == 2);
    CHECK(index[2].first_index == std::optional<std::size_t>{1});
    CHECK(index[2].last_index == std::optional<std::size_t>{4});
    CHECK(index[255].frequency == 2);
    CHECK(index[255].first_index == std::optional<std::size_t>{3});
    CHECK(index[255].last_index == std::optional<std::size_t>{7});
    CHECK(index[0].frequency == 1);
    CHECK(index[0].first_index == std::optional<std::size_t>{6});
    CHECK(index[0].last_index == std::optional<std::size_t>{6});
    CHECK(index[1] == ByteStats{});
    CHECK(index[128] == ByteStats{});

    const std::array<std::uint8_t, 1> singleton{42};
    const auto one = build(singleton);
    CHECK(one[42].frequency == 1);
    CHECK(one[42].first_index == std::optional<std::size_t>{0});
    CHECK(one[42].last_index == std::optional<std::size_t>{0});
    CHECK(one[41] == ByteStats{});

    const std::array<std::uint8_t, 4> all_same{9, 9, 9, 9};
    const auto repeated = build(all_same);
    CHECK(repeated[9].frequency == 4);
    CHECK(repeated[9].first_index == std::optional<std::size_t>{0});
    CHECK(repeated[9].last_index == std::optional<std::size_t>{3});

    CHECK(values == std::vector<std::uint8_t>({7, 2, 7, 255, 2, 7, 0, 255}));
    std::cout << checks << " checks passed\n";
}
