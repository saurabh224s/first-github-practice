#include "codec/byte_difference.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL: " #expr << " at " << __LINE__ << '\n'; return 1; } } while (false)
}

int main() {
    using byte_difference::subtract_sorted;
    using Bytes = std::vector<std::uint8_t>;
    CHECK(subtract_sorted({}, {}) == Bytes{});
    CHECK(subtract_sorted({1, 2}, {}) == Bytes({1, 2}));
    CHECK(subtract_sorted({}, {1, 2}) == Bytes{});
    CHECK(subtract_sorted({1, 3, 5}, {2, 4, 6}) == Bytes({1, 3, 5}));
    CHECK(subtract_sorted({1, 2, 3}, {1, 2, 3}) == Bytes{});
    CHECK(subtract_sorted({1, 2, 2, 2, 5}, {2, 2, 3, 5, 5}) == Bytes({1, 2}));
    CHECK(subtract_sorted({7, 7, 7}, {7}) == Bytes({7, 7}));
    CHECK(subtract_sorted({0, 0, 255}, {0, 255}) == Bytes({0}));
    CHECK(subtract_sorted({1, 2, 3, 4}, {3, 4, 5, 6}) == Bytes({1, 2}));
    CHECK(subtract_sorted({1, 1, 2, 4}, {1, 3}) == Bytes({1, 2, 4}));
    const Bytes lhs{1, 2, 4}, rhs{2, 3, 4};
    (void)subtract_sorted(lhs, rhs);
    CHECK(lhs == Bytes({1, 2, 4}) && rhs == Bytes({2, 3, 4}));
    bool rejected = false;
    try { (void)subtract_sorted({2, 1}, {1, 2}); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { (void)subtract_sorted({1, 2}, {2, 1}); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    std::cout << checks << " checks passed\n";
}
