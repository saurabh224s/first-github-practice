#include "codec/byte_subset.hpp"

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #condition << '\\n'; return 1; \
} } while (false)

template <typename Function>
bool throws_invalid_argument(Function&& function) {
    try { function(); } catch (const std::invalid_argument&) { return true; }
    return false;
}
} // namespace

int main() {
    using Bytes = std::vector<std::uint8_t>;
    using byte_subset::is_subset_sorted;

    CHECK(is_subset_sorted({}, {}));
    CHECK(is_subset_sorted({}, {1, 2, 3}));
    CHECK(is_subset_sorted({1, 2}, {1, 2, 3}));
    CHECK(is_subset_sorted({1, 2, 3}, {1, 2, 3}));
    CHECK(is_subset_sorted({2, 4}, {1, 2, 3, 4, 5}));
    CHECK(!is_subset_sorted({2, 5}, {1, 2, 3, 4}));
    CHECK(!is_subset_sorted({1, 3}, {1, 2, 2, 2}));
    CHECK(is_subset_sorted({2, 2}, {1, 2, 2, 3}));
    CHECK(!is_subset_sorted({2, 2, 2}, {1, 2, 2, 3}));
    CHECK(is_subset_sorted({0, 255}, {0, 1, 127, 255}));
    CHECK(!is_subset_sorted({255}, {0, 1, 127}));
    CHECK(is_subset_sorted({7, 7, 9}, {7, 7, 7, 9, 9}));
    CHECK(!is_subset_sorted({7, 7, 9, 9}, {7, 7, 7, 9}));
    CHECK(throws_invalid_argument([] { (void)is_subset_sorted({2, 1}, {1, 2}); }));
    CHECK(throws_invalid_argument([] { (void)is_subset_sorted({1, 2}, {2, 1}); }));

    const Bytes candidate{2, 2, 5};
    const Bytes available{1, 2, 2, 3, 5, 8};
    (void)is_subset_sorted(candidate, available);
    CHECK(candidate == Bytes({2, 2, 5}));
    CHECK(available == Bytes({1, 2, 2, 3, 5, 8}));

    std::cout << checks << " checks passed\n";
    return 0;
}
