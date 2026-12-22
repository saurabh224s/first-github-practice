#include "bitcountkit/bit_count.hpp"
#include <cstdint>
#include <iostream>
namespace {
int failures = 0;
void check(bool ok, const char* name) {
  if (ok) std::cout << "PASS " << name << '\n';
  else { std::cerr << "FAIL " << name << '\n'; ++failures; }
}
}
int main() {
  check(bitcountkit::count_set_bits(0) == 0, "zero has no set bits");
  check(bitcountkit::count_set_bits(0xffffffffffffffffULL) == 64, "all bits set");
  check(bitcountkit::count_set_bits(0xf0f0ULL) == 8, "mixed bit population");
  check(bitcountkit::hamming_distance(0b1010, 0b0110) == 2, "Hamming distance");
  check(bitcountkit::count_leading_zeros(0) == 64, "zero leading-zero convention");
  check(bitcountkit::count_trailing_zeros(0) == 64, "zero trailing-zero convention");
  check(bitcountkit::count_leading_zeros(1) == 63, "leading zeros of one");
  check(bitcountkit::count_trailing_zeros(8) == 3, "trailing zeros of eight");
  check(bitcountkit::count_set_bits(0x8000000000000001ULL) == 2, "high and low bits");
  return failures == 0 ? 0 : 1;
}
