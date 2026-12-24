#include "codec/byte_symmetric_difference.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL: " #expr << " at " << __LINE__ << '\n'; return 1; } } while (false)
}
int main() {
    using byte_symmetric_difference::symmetric_difference_sorted;
    using Bytes = std::vector<std::uint8_t>;
    CHECK(symmetric_difference_sorted({}, {}) == Bytes{});
    CHECK(symmetric_difference_sorted({1, 2}, {}) == Bytes({1, 2}));
    CHECK(symmetric_difference_sorted({}, {1, 2}) == Bytes({1, 2}));
    CHECK(symmetric_difference_sorted({1, 3}, {2, 4}) == Bytes({1, 2, 3, 4}));
    CHECK(symmetric_difference_sorted({1, 2}, {1, 2}) == Bytes{});
    CHECK(symmetric_difference_sorted({1, 2, 2, 2, 5}, {2, 2, 3, 5, 5}) == Bytes({1, 2, 3, 5}));
    CHECK(symmetric_difference_sorted({7, 7, 7}, {7}) == Bytes({7, 7}));
    CHECK(symmetric_difference_sorted({0, 0, 255}, {0, 255, 255}) == Bytes({0, 255}));
    CHECK(symmetric_difference_sorted({1, 2, 3}, {3, 4, 5}) == Bytes({1, 2, 4, 5}));
    const Bytes lhs{1, 2, 4}, rhs{2, 3, 4};
    (void)symmetric_difference_sorted(lhs, rhs);
    CHECK(lhs == Bytes({1, 2, 4}) && rhs == Bytes({2, 3, 4}));
    bool rejected = false;
    try { (void)symmetric_difference_sorted({2, 1}, {1, 2}); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { (void)symmetric_difference_sorted({1, 2}, {2, 1}); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    std::cout << checks << " checks passed\n";
}
