#include "bitparity/bit_parity.hpp"

#include <cstdint>
#include <iostream>
#include <limits>

namespace {
int failures = 0;

void check(bool condition, const char* description) {
    if (!condition) {
        std::cerr << "FAIL: " << description << '\n';
        ++failures;
    }
}
}  // namespace

int main() {
    using bitparity::has_odd_parity;
    using bitparity::parity;

    check(parity(0) == 0U, "zero has even parity");
    check(!has_odd_parity(0), "zero is not odd parity");
    check(parity(1) == 1U, "one set bit has odd parity");
    check(parity(3) == 0U, "two set bits have even parity");
    check(parity(7) == 1U, "three set bits have odd parity");
    check(parity(0xAAAAAAAAAAAAAAAAULL) == 0U,
          "alternating pattern with 32 set bits is even");
    check(parity(0x5555555555555555ULL) == 0U,
          "complementary alternating pattern is even");
    check(parity(std::numeric_limits<std::uint64_t>::max()) == 0U,
          "all 64 bits set has even parity");
    check(parity(std::uint64_t{1} << 63U) == 1U,
          "highest bit alone has odd parity");
    check(parity((std::uint64_t{1} << 63U) | 1U) == 0U,
          "highest and lowest bits have even parity");

    if (failures != 0) {
        std::cerr << failures << " regression check(s) failed\n";
        return 1;
    }
    std::cout << "10 regression checks passed\n";
    return 0;
}
