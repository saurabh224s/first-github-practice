#include "codec/byte_binary_search.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #condition << '\n'; return 1; } \
} while (false)

template <class Function>
bool throws_invalid_argument(Function&& function) {
    try { function(); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}
} // namespace

int main() {
    using Bytes = std::vector<std::uint8_t>;
    using byte_binary_search::find_first;

    CHECK(!find_first(Bytes{}, 0).has_value());
    CHECK(!find_first(Bytes{4}, 3).has_value());
    CHECK(find_first(Bytes{4}, 4) == std::optional<std::size_t>{0});
    CHECK(!find_first(Bytes{4}, 5).has_value());
    CHECK(find_first(Bytes{1, 2, 3, 4, 5}, 1) == std::optional<std::size_t>{0});
    CHECK(find_first(Bytes{1, 2, 3, 4, 5}, 3) == std::optional<std::size_t>{2});
    CHECK(find_first(Bytes{1, 2, 3, 4, 5}, 5) == std::optional<std::size_t>{4});
    CHECK(!find_first(Bytes{1, 2, 3, 4, 5}, 0).has_value());
    CHECK(!find_first(Bytes{1, 2, 3, 4, 5}, 6).has_value());
    CHECK(find_first(Bytes{1, 2, 2, 2, 5}, 2) == std::optional<std::size_t>{1});
    CHECK(find_first(Bytes{7, 7, 7, 7}, 7) == std::optional<std::size_t>{0});
    CHECK(find_first(Bytes{0, 0, 1, 255}, 0) == std::optional<std::size_t>{0});
    CHECK(find_first(Bytes{0, 1, 255, 255}, 255) == std::optional<std::size_t>{2});
    CHECK(!find_first(Bytes{0, 1, 255}, 128).has_value());
    CHECK(throws_invalid_argument([] { (void)find_first(Bytes{2, 1}, 1); }));
    CHECK(throws_invalid_argument([] { (void)find_first(Bytes{1, 3, 2}, 2); }));
    CHECK(throws_invalid_argument([] { (void)find_first(Bytes{3, 2, 1}, 2); }));

    const Bytes original{1, 2, 2, 5};
    const auto copy = original;
    (void)find_first(original, 2);
    CHECK(original == copy);

    constexpr std::array<std::uint8_t, 4> array_values{1, 2, 2, 5};
    CHECK(find_first(array_values, 2) == std::optional<std::size_t>{1});

    std::cout << checks << " checks passed\n";
}
