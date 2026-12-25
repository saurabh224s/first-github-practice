#include "codec/byte_equal_range.hpp"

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
    using byte_equal_range::find;

    CHECK(find(Bytes{}, 0).first == 0 && find(Bytes{}, 0).last == 0);
    CHECK(find(Bytes{5}, 4).first == 0 && find(Bytes{5}, 4).last == 0);
    CHECK(find(Bytes{5}, 5).first == 0 && find(Bytes{5}, 5).last == 1);
    CHECK(find(Bytes{5}, 6).first == 1 && find(Bytes{5}, 6).last == 1);
    CHECK(find(Bytes{1, 2, 3, 4}, 1).first == 0);
    CHECK(find(Bytes{1, 2, 3, 4}, 1).last == 1);
    CHECK(find(Bytes{1, 2, 3, 4}, 3).first == 2);
    CHECK(find(Bytes{1, 2, 3, 4}, 3).last == 3);
    CHECK(find(Bytes{1, 2, 2, 2, 3}, 2).first == 1);
    CHECK(find(Bytes{1, 2, 2, 2, 3}, 2).last == 4);
    CHECK(find(Bytes{1, 2, 2, 2, 3}, 2).size() == 3);
    CHECK(find(Bytes{7, 7, 7}, 7).first == 0);
    CHECK(find(Bytes{7, 7, 7}, 7).last == 3);
    CHECK(find(Bytes{0, 0, 1, 255}, 0).size() == 2);
    CHECK(find(Bytes{0, 255, 255}, 255).first == 1);
    CHECK(find(Bytes{0, 255, 255}, 255).last == 3);
    CHECK(throws_invalid_argument([] { (void)find(Bytes{2, 1}, 1); }));
    CHECK(throws_invalid_argument([] { (void)find(Bytes{1, 3, 2}, 2); }));

    const Bytes original{1, 2, 2, 5};
    const auto copy = original;
    (void)find(original, 2);
    CHECK(original == copy);

    constexpr std::array<std::uint8_t, 4> array_values{1, 2, 2, 5};
    const auto array_range = find(array_values, 2);
    CHECK(array_range.first == 1 && array_range.last == 3);

    std::cout << checks << " checks passed\n";
}
