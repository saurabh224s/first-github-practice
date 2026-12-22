#include "bitrotate/bit_rotate.hpp"

#include <cstdint>
#include <iostream>

namespace {
int failures = 0;
void check(bool condition, const char* name) {
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}
}

int main() {
    using bitrotate::byte_swap;
    using bitrotate::reverse_bits;
    using bitrotate::rotate_left;
    using bitrotate::rotate_right;

    check(rotate_left(1U, 1U) == 2U, "left one");
    check(rotate_right(2U, 1U) == 1U, "right one");
    check(rotate_left(0x8000000000000000ULL, 1U) == 1U, "left wraps high bit");
    check(rotate_right(1U, 1U) == 0x8000000000000000ULL, "right wraps low bit");
    check(rotate_left(0x1234ULL, 64U) == 0x1234ULL, "left modulo width");
    check(rotate_right(0x1234ULL, 128U) == 0x1234ULL, "right modulo width");
    check(rotate_left(0x1234ULL, 0U) == 0x1234ULL, "zero shift");
    check(reverse_bits(1U) == 0x8000000000000000ULL, "reverse low bit");
    check(reverse_bits(0U) == 0U, "reverse zero");
    check(reverse_bits(0xffffffffffffffffULL) == 0xffffffffffffffffULL, "reverse all ones");
    check(byte_swap(0x0102030405060708ULL) == 0x0807060504030201ULL, "byte swap");
    check(byte_swap(0ULL) == 0ULL, "byte swap zero");

    if (failures != 0) {
        std::cerr << failures << " regression check(s) failed\n";
        return 1;
    }
    std::cout << "12 regression checks passed\n";
    return 0;
}
