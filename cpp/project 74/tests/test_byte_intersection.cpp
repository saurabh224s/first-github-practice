#include "codec/byte_intersection.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL: " #expr << " at " << __LINE__ << '\\n'; return 1; } } while (false)
}
int main() {
    using byte_intersection::intersect_sorted;
    CHECK(intersect_sorted({}, {}) == std::vector<std::uint8_t>{});
    CHECK(intersect_sorted({1, 2}, {}) == std::vector<std::uint8_t>{});
    CHECK(intersect_sorted({}, {1, 2}) == std::vector<std::uint8_t>{});
    CHECK(intersect_sorted({1, 3, 5}, {2, 4, 6}) == std::vector<std::uint8_t>{});
    CHECK(intersect_sorted({1, 2, 3}, {1, 2, 3}) == std::vector<std::uint8_t>({1, 2, 3}));
    CHECK(intersect_sorted({1, 2, 2, 2, 5}, {2, 2, 3, 5, 5}) == std::vector<std::uint8_t>({2, 2, 5}));
    CHECK(intersect_sorted({7, 7, 7}, {7}) == std::vector<std::uint8_t>({7}));
    CHECK(intersect_sorted({0, 255}, {0, 1, 255}) == std::vector<std::uint8_t>({0, 255}));
    CHECK(intersect_sorted({1, 2, 3, 4}, {3, 4, 5, 6}) == std::vector<std::uint8_t>({3, 4}));
    const std::vector<std::uint8_t> lhs{1, 2, 4}, rhs{2, 3, 4};
    (void)intersect_sorted(lhs, rhs);
    CHECK(lhs == std::vector<std::uint8_t>({1, 2, 4}) && rhs == std::vector<std::uint8_t>({2, 3, 4}));
    bool rejected = false;
    try { (void)intersect_sorted({2, 1}, {1, 2}); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { (void)intersect_sorted({1, 2}, {2, 1}); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    std::cout << checks << " checks passed\\n";
}
