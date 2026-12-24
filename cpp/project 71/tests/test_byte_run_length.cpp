#include "codec/byte_run_length.hpp"

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #condition << '\n'; return 1; \
} } while (false)
}

int main() {
    using byte_run_length::Run;
    using byte_run_length::decode;
    using byte_run_length::encode;

    CHECK(encode({}).empty());
    CHECK(decode({}).empty());

    const std::vector<std::uint8_t> one{42};
    CHECK((encode(one) == std::vector<Run>{{42, 1}}));
    CHECK(decode(encode(one)) == one);

    const std::vector<std::uint8_t> same{7, 7, 7, 7, 7};
    CHECK((encode(same) == std::vector<Run>{{7, 5}}));
    CHECK(decode(encode(same)) == same);

    const std::vector<std::uint8_t> mixed{1, 1, 2, 2, 2, 3, 1, 1};
    CHECK((encode(mixed) == std::vector<Run>{{1, 2}, {2, 3}, {3, 1}, {1, 2}}));
    CHECK(decode(encode(mixed)) == mixed);

    const std::vector<std::uint8_t> alternating{0, 255, 0, 255};
    CHECK(encode(alternating).size() == alternating.size());
    CHECK(decode(encode(alternating)) == alternating);

    const std::vector<Run> adjacent_equal{{9, 2}, {9, 3}};
    CHECK((decode(adjacent_equal) == std::vector<std::uint8_t>{9, 9, 9, 9, 9}));

    bool rejected_zero = false;
    try { (void)decode({Run{5, 0}}); }
    catch (const std::invalid_argument&) { rejected_zero = true; }
    CHECK(rejected_zero);

    bool rejected_overflow = false;
    try { (void)decode({Run{1, static_cast<std::size_t>(-1)}, Run{2, 1}}); }
    catch (const std::length_error&) { rejected_overflow = true; }
    CHECK(rejected_overflow);

    std::cout << checks << " checks passed\n";
}
