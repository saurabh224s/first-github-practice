#include "bithamming/hamming.hpp"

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
    using bithamming::distance;

    CHECK(distance(0, 0) == 0);
    CHECK(distance(0, 1) == 1);
    CHECK(distance(0, 0x0f) == 4);
    CHECK(distance(0xf0, 0x0f) == 8);
    CHECK(distance(0xaa, 0x55) == 8);
    CHECK(distance(0, std::numeric_limits<std::uint64_t>::max()) == 64);
    CHECK(distance(std::numeric_limits<std::uint64_t>::max(),
                   std::numeric_limits<std::uint64_t>::max()) == 0);
    CHECK(distance(0x8000000000000000ULL, 0) == 1);
    CHECK(distance(0x0123456789abcdefULL, 0xfedcba9876543210ULL) == 64);

    if (failures != 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "9 checks passed\n";
    return 0;
}
