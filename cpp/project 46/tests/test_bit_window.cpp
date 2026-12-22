#include "bitwindow/bit_window.hpp"

#include <cstdint>
#include <iostream>
#include <limits>

namespace {
int failures = 0;
#define CHECK(expression) do { \
    if (!(expression)) { \
        std::cerr << "FAIL line " << __LINE__ << ": " #expression "\n"; \
        ++failures; \
    } \
} while (false)
}

int main() {
    using bitwindow::low_mask;
    using bitwindow::range_mask;

    CHECK(low_mask(1) == std::optional<std::uint64_t>{1});
    CHECK(low_mask(4) == std::optional<std::uint64_t>{15});
    CHECK(low_mask(63) == std::optional<std::uint64_t>{0x7fffffffffffffffULL});
    CHECK(low_mask(64) == std::optional<std::uint64_t>{std::numeric_limits<std::uint64_t>::max()});
    CHECK(!low_mask(0));
    CHECK(!low_mask(65));

    CHECK(range_mask(0, 1) == std::optional<std::uint64_t>{1});
    CHECK(range_mask(4, 4) == std::optional<std::uint64_t>{0xf0});
    CHECK(range_mask(63, 1) == std::optional<std::uint64_t>{0x8000000000000000ULL});
    CHECK(range_mask(0, 64) == std::optional<std::uint64_t>{std::numeric_limits<std::uint64_t>::max()});
    CHECK(!range_mask(64, 1));
    CHECK(!range_mask(0, 0));
    CHECK(!range_mask(63, 2));
    CHECK(!range_mask(1, 64));

    if (failures != 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "14 checks passed\n";
    return 0;
}
