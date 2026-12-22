#include "bitscankit/bit_scan.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
namespace {
int failures = 0;
int checks = 0;
void check(bool condition, const char* message) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; ++failures; }
}
}
int main() {
    using namespace bitscankit;
    check(!first_set_bit(0).has_value(), "zero has no set bit");
    check(first_set_bit(1) == 0U, "lowest set bit");
    check(first_set_bit(40) == 3U, "first set bit in mixed value");
    check(first_set_bit(std::uint64_t{1} << 63U) == 63U, "highest set bit");
    check(first_clear_bit(0) == 0U, "zero has first clear bit at zero");
    check(first_clear_bit(7) == 3U, "first clear bit after low run");
    check(!first_clear_bit(std::numeric_limits<std::uint64_t>::max()).has_value(),
          "all-ones value has no clear bit");
    check(set_bit_positions(0).empty(), "zero has empty set-bit list");
    check(set_bit_positions(13) == std::vector<unsigned>({0U, 2U, 3U}),
          "enumerate set bits in ascending order");
    check(set_bit_positions(std::uint64_t{1} << 63U) == std::vector<unsigned>({63U}),
          "enumerate highest bit");
    check(set_bit_positions(std::numeric_limits<std::uint64_t>::max()).size() == 64U,
          "enumerate all 64 bits");
    check(set_bit_positions(0x8000000000000005ULL) ==
          std::vector<unsigned>({0U, 2U, 63U}), "enumerate sparse high and low bits");
    if (failures != 0) {
        std::cerr << failures << " of " << checks << " checks failed\n";
        return 1;
    }
    std::cout << checks << " regression checks passed\n";
    return 0;
}
