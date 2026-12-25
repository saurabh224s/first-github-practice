#include "codec/byte_upper_bound.hpp"

#include <array>
#include <cstdint>
#include <iostream>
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
    using byte_upper_bound::find;

    CHECK(find(Bytes{}, 0) == 0);
    CHECK(find(Bytes{5}, 4) == 0);
    CHECK(find(Bytes{5}, 5) == 1);
    CHECK(find(Bytes{5}, 6) == 1);
    CHECK(find(Bytes{1, 2, 3, 4}, 0) == 0);
    CHECK(find(Bytes{1, 2, 3, 4}, 1) == 1);
    CHECK(find(Bytes{1, 2, 3, 4}, 2) == 2);
    CHECK(find(Bytes{1, 2, 3, 4}, 4) == 4);
    CHECK(find(Bytes{1, 2, 2, 2, 3}, 2) == 4);
    CHECK(find(Bytes{1, 1, 1, 1}, 1) == 4);
    CHECK(find(Bytes{0, 0, 1, 255}, 0) == 2);
    CHECK(find(Bytes{0, 255, 255}, 254) == 1);
    CHECK(find(Bytes{0, 255, 255}, 255) == 3);
    CHECK(find(Bytes{7, 7, 9, 12}, 8) == 2);
    CHECK(find(Bytes{7, 7, 9, 12}, 10) == 3);
    CHECK(throws_invalid_argument([] { (void)find(Bytes{2, 1}, 1); }));
    CHECK(throws_invalid_argument([] { (void)find(Bytes{1, 3, 2}, 2); }));

    const Bytes original{1, 2, 2, 5};
    const auto copy = original;
    (void)find(original, 2);
    CHECK(original == copy);

    constexpr std::array<std::uint8_t, 4> array_values{1, 2, 2, 5};
    CHECK(find(array_values, 2) == 3);

    std::cout << checks << " checks passed\n";
}
