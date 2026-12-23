#include "bitgap/bit_gap.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
int main() {
  unsigned failures = 0;
  const auto check = [&](std::uint64_t value, unsigned expected, const char* name) {
    if (bitgap::longest_binary_gap(value) != expected) {
      std::cerr << "FAIL: " << name << '\n';
      ++failures;
    }
  };
  check(0, 0, "zero");
  check(1, 0, "single one");
  check(9, 2, "1001");
  check(529, 4, "1000010001");
  check(20, 1, "10100 trailing zeros ignored");
  check(15, 0, "consecutive ones");
  check(32, 0, "power of two");
  check(std::numeric_limits<std::uint64_t>::max(), 0, "all ones");
  check(std::uint64_t{1} << 63, 0, "highest bit only");
  check((std::uint64_t{1} << 63) | 1, 62, "full-width bounded gap");
  if (failures == 0) std::cout << "10 checks passed\n";
  return failures == 0 ? 0 : 1;
}
