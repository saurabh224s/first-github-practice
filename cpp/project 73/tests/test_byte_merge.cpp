#include "codec/byte_merge.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL: " #expr << " at " << __LINE__ << '\n'; return 1; } } while (false)
}
int main() {
    using byte_merge::merge_sorted;
    CHECK(merge_sorted({}, {}) == std::vector<std::uint8_t>{});
    CHECK(merge_sorted({1, 2}, {}) == std::vector<std::uint8_t>({1, 2}));
    CHECK(merge_sorted({}, {3, 4}) == std::vector<std::uint8_t>({3, 4}));
    CHECK(merge_sorted({1, 3}, {2, 4}) == std::vector<std::uint8_t>({1, 2, 3, 4}));
    CHECK(merge_sorted({1, 3, 3}, {2, 3, 7}) == std::vector<std::uint8_t>({1, 2, 3, 3, 3, 7}));
    CHECK(merge_sorted({4, 4}, {4, 4}) == std::vector<std::uint8_t>({4, 4, 4, 4}));
    CHECK(merge_sorted({0, 255}, {0, 255}) == std::vector<std::uint8_t>({0, 0, 255, 255}));
    CHECK(merge_sorted({1, 2, 3}, {9, 10}) == std::vector<std::uint8_t>({1, 2, 3, 9, 10}));
    CHECK(merge_sorted({9, 10}, {1, 2, 3}) == std::vector<std::uint8_t>({1, 2, 3, 9, 10}));
    const std::vector<std::uint8_t> lhs{1, 5}, rhs{2, 6};
    (void)merge_sorted(lhs, rhs);
    CHECK(lhs == std::vector<std::uint8_t>({1, 5}) && rhs == std::vector<std::uint8_t>({2, 6}));
    bool rejected = false;
    try { (void)merge_sorted({2, 1}, {3, 4}); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { (void)merge_sorted({1, 2}, {4, 3}); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    std::cout << checks << " checks passed\n";
}
