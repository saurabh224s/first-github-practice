#include "bitflagkit/bit_flag.hpp"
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
    using namespace bitflagkit;
    check(set_bit(0, 0) == 1U, "set lowest bit");
    check(set_bit(0, 63) == (std::uint64_t{1} << 63U), "set highest bit");
    check(clear_bit(7, 1) == 5U, "clear middle bit");
    check(clear_bit(7, 3) == 7U, "clearing an already-clear bit is unchanged");
    check(clear_bit(std::numeric_limits<std::uint64_t>::max(), 63) ==
          (std::numeric_limits<std::uint64_t>::max() >> 1U), "clear highest bit");
    check(toggle_bit(5, 1) == 7U, "toggle clear bit on");
    check(toggle_bit(7, 1) == 5U, "toggle set bit off");
    check(toggle_bit(0, 63) == (std::uint64_t{1} << 63U), "toggle highest bit on");
    check(test_bit(8, 3) == true, "test set bit");
    check(test_bit(8, 2) == false, "test clear bit");
    check(!set_bit(0, 64).has_value(), "reject out-of-range set");
    check(!clear_bit(0, 64).has_value(), "reject out-of-range clear");
    check(!toggle_bit(0, 64).has_value(), "reject out-of-range toggle");
    check(!test_bit(std::numeric_limits<std::uint64_t>::max(), 64).has_value(),
          "reject out-of-range test");
    if (failures != 0) {
        std::cerr << failures << " of " << checks << " check(s) failed\n";
        return 1;
    }
    std::cout << checks << " regression checks passed\n";
    return 0;
}
