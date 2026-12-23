#include "bitmirror/bit_mirror.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
int main() {
  unsigned failures = 0;
  const auto check = [&](std::uint64_t x, unsigned w, std::uint64_t expected, const char* name) {
    if (bitmirror::reverse_low_bits(x, w) != expected) { std::cerr << "FAIL: " << name << '\n'; ++failures; }
  };
  check(0, 1, 0, "zero");
  check(1, 4, 8, "one in four bits");
  check(0b1101, 4, 0b1011, "four-bit reversal");
  check(0b10110000, 4, 0, "discard bits above width");
  check(0b10110001, 8, 0b10001101, "eight-bit reversal");
  check(0xaaaaaaaaaaaaaaaaULL, 64, 0x5555555555555555ULL, "64-bit alternating");
  check(std::numeric_limits<std::uint64_t>::max(), 64, std::numeric_limits<std::uint64_t>::max(), "64-bit all ones");
  check(0x8000000000000000ULL, 64, 1, "highest bit to lowest");
  bool rejected = false;
  try { (void)bitmirror::reverse_low_bits(1, 0); } catch (const std::invalid_argument&) { rejected = true; }
  if (!rejected) { std::cerr << "FAIL: zero width\n"; ++failures; }
  rejected = false;
  try { (void)bitmirror::reverse_low_bits(1, 65); } catch (const std::invalid_argument&) { rejected = true; }
  if (!rejected) { std::cerr << "FAIL: width 65\n"; ++failures; }
  if (!failures) std::cout << "10 checks passed\n";
  return failures ? 1 : 0;
}
