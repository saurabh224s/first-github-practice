#include "stats/byte_entropy.hpp"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

namespace {
int failures = 0;
int checks = 0;
#define CHECK(condition) do { \
    ++checks; \
    if (!(condition)) { \
        std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n"; \
        ++failures; \
    } \
} while (false)

bool near(double actual, double expected) {
    return std::abs(actual - expected) < 1e-9;
}
}

int main() {
    using byte_entropy::bits_per_byte;
    CHECK(near(bits_per_byte({}), 0.0));
    CHECK(near(bits_per_byte({42}), 0.0));
    CHECK(near(bits_per_byte({7, 7, 7, 7, 7}), 0.0));
    CHECK(near(bits_per_byte({0, 0, 1, 1}), 1.0));
    CHECK(near(bits_per_byte({0, 1, 2, 3}), 2.0));
    CHECK(near(bits_per_byte({0, 0, 0, 1}), 0.8112781244591328));

    std::vector<std::uint8_t> all(256);
    for (std::size_t i = 0; i < all.size(); ++i) {
        all[i] = static_cast<std::uint8_t>(i);
    }
    CHECK(near(bits_per_byte(all), 8.0));

    const std::vector<std::uint8_t> original{0, 1, 1, 255};
    const auto copy = original;
    (void)bits_per_byte(original);
    CHECK(original == copy);

    if (failures != 0) {
        std::cerr << failures << " of " << checks << " checks failed\n";
        return 1;
    }
    std::cout << checks << " checks passed\n";
}
