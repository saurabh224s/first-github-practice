#include "codec/byte_unique.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int checks = 0;

void check(bool condition, const char* label) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << label << '\n';
        std::exit(1);
    }
}
} // namespace

int main() {
    using byte_unique::preserve_first;

    check(preserve_first({}).empty(), "empty input");
    check(preserve_first({7}) == std::vector<std::uint8_t>{7},
          "single byte");
    check(preserve_first({5, 5, 5}) == std::vector<std::uint8_t>{5},
          "all repeated");
    check(preserve_first({1, 2, 3}) ==
              std::vector<std::uint8_t>({1, 2, 3}),
          "all distinct");
    check(preserve_first({3, 1, 3, 2, 1}) ==
              std::vector<std::uint8_t>({3, 1, 2}),
          "stable first-occurrence order");
    check(preserve_first({0, 255, 0, 255}) ==
              std::vector<std::uint8_t>({0, 255}),
          "byte boundaries");
    check(preserve_first({9, 9, 8, 8, 9}) ==
              std::vector<std::uint8_t>({9, 8}),
          "separated duplicates");
    check(preserve_first({42, 42, 42, 7, 7, 42}) ==
              std::vector<std::uint8_t>({42, 7}),
          "long groups");
    const auto sixteen =
        preserve_first({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15});
    check(sixteen.size() == 16, "sixteen distinct values");
    check(sixteen.front() == 0 && sixteen.back() == 15,
          "preserve endpoints");

    std::vector<std::uint8_t> all;
    for (unsigned i = 0; i < 256; ++i) {
        all.push_back(static_cast<std::uint8_t>(i));
    }
    const auto original_all = all;
    const auto all_unique = preserve_first(all);
    check(all_unique == all, "all 256 byte values");
    check(preserve_first(all_unique) == all_unique, "idempotence");
    check(all == original_all, "input remains unchanged");

    std::cout << checks << " checks passed\n";
}
