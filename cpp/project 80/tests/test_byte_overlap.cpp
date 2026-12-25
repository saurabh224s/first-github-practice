#include "codec/byte_overlap.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #condition << '\\n'; return 1; } \
} while (false)
template<class F>
bool throws_invalid_argument(F&& function) {
    try { function(); } catch (const std::invalid_argument&) { return true; }
    return false;
}
} // namespace

int main() {
    using Bytes = std::vector<std::uint8_t>;
    using byte_overlap::count_distinct_common_sorted;
    CHECK(count_distinct_common_sorted({}, {}) == 0);
    CHECK(count_distinct_common_sorted({}, {1, 2}) == 0);
    CHECK(count_distinct_common_sorted({1, 2}, {}) == 0);
    CHECK(count_distinct_common_sorted({1, 3, 5}, {2, 4, 6}) == 0);
    CHECK(count_distinct_common_sorted({1, 2, 3}, {1, 2, 3}) == 3);
    CHECK(count_distinct_common_sorted({1, 2, 2, 2, 3}, {2}) == 1);
    CHECK(count_distinct_common_sorted({1, 1, 2, 2}, {1, 1, 1, 2}) == 2);
    CHECK(count_distinct_common_sorted({1, 2, 3, 4}, {2, 4}) == 2);
    CHECK(count_distinct_common_sorted({2, 4}, {1, 2, 3, 4, 5}) == 2);
    CHECK(count_distinct_common_sorted({0, 0, 255}, {0, 255, 255}) == 2);
    CHECK(count_distinct_common_sorted({7}, {7, 7, 7}) == 1);
    CHECK(count_distinct_common_sorted({7, 7, 7}, {8}) == 0);
    CHECK(throws_invalid_argument([] { (void)count_distinct_common_sorted({2, 1}, {3}); }));
    CHECK(throws_invalid_argument([] { (void)count_distinct_common_sorted({1}, {3, 2}); }));
    const Bytes left{1, 2, 2, 4}, right{2, 3, 4, 4};
    (void)count_distinct_common_sorted(left, right);
    CHECK(left == Bytes({1, 2, 2, 4}));
    CHECK(right == Bytes({2, 3, 4, 4}));
    std::cout << checks << " checks passed\n";
}
