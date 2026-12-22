#include "bitrun/bit_runs.hpp"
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
  auto s = bitrun::analyze(0);
  check(s.longest_ones == 0 && s.longest_zeros == 64 &&
        s.one_runs == 0 && s.zero_runs == 1, "all zero bits");
  s = bitrun::analyze(UINT64_MAX);
  check(s.longest_ones == 64 && s.longest_zeros == 0 &&
        s.one_runs == 1 && s.zero_runs == 0, "all one bits");
  s = bitrun::analyze(0b00111100);
  check(s.longest_ones == 4 && s.longest_zeros == 58 &&
        s.one_runs == 1 && s.zero_runs == 2, "single middle run");
  s = bitrun::analyze(0b01010101);
  check(s.longest_ones == 1 && s.longest_zeros == 57 &&
        s.one_runs == 4 && s.zero_runs == 4, "alternating bits");
  s = bitrun::analyze(0b111100001111);
  check(s.longest_ones == 4 && s.longest_zeros == 52 &&
        s.one_runs == 2 && s.zero_runs == 2, "two one-runs");
  s = bitrun::analyze(1ULL << 63);
  check(s.longest_ones == 1 && s.longest_zeros == 63 &&
        s.one_runs == 1 && s.zero_runs == 1, "highest bit boundary");
  return failures == 0 ? 0 : 1;
}
