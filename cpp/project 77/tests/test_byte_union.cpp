#include "codec/byte_union.hpp"

#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { \
    std::cerr << "FAIL: " #expr " at line " << __LINE__ << '\\n'; return 1; \
} } while (false)
}

int main() {
    using byte_union::union_sorted;
    using Bytes = std::vector<std::uint8_t>;

    CHECK(union_sorted({}, {}) == Bytes{});
    CHECK(union_sorted({1, 2}, {}) == Bytes({1, 2}));
    CHECK(union_sorted({}, {1, 2}) == Bytes({1, 2}));
    CHECK(union_sorted({1, 3}, {2, 4}) == Bytes({1, 2, 3, 4}));
    CHECK(union_sorted({1, 2}, {1, 2}) == Bytes({1, 2}));
    CHECK(union_sorted({1, 2, 2, 3, 5, 8}, {2, 4, 5, 5}) ==
          Bytes({1, 2, 2, 3, 4, 5, 5, 8}));
    CHECK(union_sorted({7}, {7, 7, 7}) == Bytes({7, 7, 7}));
    CHECK(union_sorted({7, 7, 7}, {7}) == Bytes({7, 7, 7}));
    CHECK(union_sorted({0, 0, 255}, {0, 255, 255}) == Bytes({0, 0, 255, 255}));
    CHECK(union_sorted({4, 4, 4}, {4, 4}) == Bytes({4, 4, 4}));
    const Bytes lhs{1, 2, 4}, rhs{2, 3, 4};
    (void)union_sorted(lhs, rhs);
    CHECK(lhs == Bytes({1, 2, 4}) && rhs == Bytes({2, 3, 4}));
    bool rejected = false;
    try { (void)union_sorted({2, 1}, {1, 2}); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { (void)union_sorted({1, 2}, {2, 1}); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);

    std::cout << checks << " checks passed\\n";
}
