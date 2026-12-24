#include "stats/byte_runs.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #condition << '\n'; return 1; \
} } while (false)
}

int main() {
    using byte_runs::analyze;
    const auto empty = analyze({});
    CHECK(empty.run_count == 0);
    CHECK(empty.longest_run == 0);

    const auto single = analyze({42});
    CHECK(single.run_count == 1);
    CHECK(single.longest_run == 1);

    const auto same = analyze({7, 7, 7, 7});
    CHECK(same.run_count == 1);
    CHECK(same.longest_run == 4);

    const auto alternating = analyze({1, 2, 1, 2});
    CHECK(alternating.run_count == 4);
    CHECK(alternating.longest_run == 1);

    const auto mixed = analyze({1, 1, 2, 2, 2, 3, 1, 1});
    CHECK(mixed.run_count == 4);
    CHECK(mixed.longest_run == 3);

    const auto boundaries = analyze({0, 0, 255, 255, 255});
    CHECK(boundaries.run_count == 2);
    CHECK(boundaries.longest_run == 3);

    std::cout << checks << " checks passed\n";
}
