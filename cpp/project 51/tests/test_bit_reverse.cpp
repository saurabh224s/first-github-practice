#include "bitreverse/bit_reverse.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
int main() {
  unsigned failures = 0;
  const auto check = [&](std::uint64_t in, std::uint64_t expected, const char* name) {
    if (bitreverse::reverse_bits(in) != expected) { std::cerr << "FAIL: " << name << '\n'; ++failures; }
  };
  check(0, 0, "zero");
  check(1, std::uint64_t{1} << 63, "lowest bit to highest");
  check(std::uint64_t{1} << 63, 1, "highest bit to lowest");
  check(std::numeric_limits<std::uint64_t>::max(), std::numeric_limits<std::uint64_t>::max(), "all ones");
  check(0x0123456789abcdefULL, 0xf7b3d591e6a2c480ULL, "asymmetric pattern");
  check(0xaaaaaaaaaaaaaaaaULL, 0x5555555555555555ULL, "alternating bits");
  check(0x5555555555555555ULL, 0xaaaaaaaaaaaaaaaaULL, "inverse alternating bits");
  check(0x8000000000000001ULL, 0x8000000000000001ULL, "symmetric endpoints");
  if (failures == 0) std::cout << "8 checks passed\n";
  return failures == 0 ? 0 : 1;
}
