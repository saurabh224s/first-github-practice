#include "bitbounds/bit_bounds.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
int main() {
    int failures = 0;
    const auto check = [&](bool condition, const char* label) {
        if (!condition) { std::cerr << "FAIL: " << label << '\n'; ++failures; }
    };
    check(!bitbounds::is_power_of_two(0), "zero is not a power");
    check(bitbounds::is_power_of_two(1), "one is a power");
    check(bitbounds::is_power_of_two(1ULL << 63), "top bit is a power");
    check(!bitbounds::is_power_of_two(12), "12 is not a power");
    check(bitbounds::floor_power_of_two(1) == 1, "floor one");
    check(bitbounds::floor_power_of_two(15) == 8, "floor 15");
    check(bitbounds::floor_power_of_two(UINT64_MAX) == (1ULL << 63), "floor max");
    check(!bitbounds::floor_power_of_two(0), "floor zero rejected");
    check(bitbounds::ceil_power_of_two(1) == 1, "ceil one");
    check(bitbounds::ceil_power_of_two(9) == 16, "ceil nine");
    check(bitbounds::ceil_power_of_two(1ULL << 63) == (1ULL << 63), "ceil top power");
    check(!bitbounds::ceil_power_of_two((1ULL << 63) + 1), "ceil overflow rejected");
    check(!bitbounds::ceil_power_of_two(0), "ceil zero rejected");
    if (failures == 0) std::cout << "13 checks passed\n";
    return failures == 0 ? 0 : 1;
}
