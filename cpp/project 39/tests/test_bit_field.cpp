#include "bitfieldkit/bit_field.hpp"
#include <cstdint>
#include <iostream>
namespace {
int failures = 0;
void check(const bool condition, const char* name) {
  if (condition) std::cout << "PASS " << name << '\n';
  else { std::cerr << "FAIL " << name << '\n'; ++failures; }
}
}
int main() {
  std::uint64_t out = 999;
  check(bitfieldkit::extract(0b11011010, 1, 3, out) && out == 5, "extract middle field");
  check(bitfieldkit::extract(0xffffffffffffffffULL, 0, 64, out) &&
        out == 0xffffffffffffffffULL, "extract full width");
  check(bitfieldkit::extract(0x8000000000000000ULL, 63, 1, out) && out == 1,
        "extract top bit");
  check(bitfieldkit::insert(0, 4, 4, 0xa, out) && out == 0xa0, "insert field");
  check(bitfieldkit::insert(0xffff, 4, 4, 0, out) && out == 0xf00f,
        "clear field while preserving neighbors");
  check(bitfieldkit::insert(7, 0, 64, 42, out) && out == 42, "insert full width");
  out = 123;
  check(!bitfieldkit::extract(0, 64, 1, out) && out == 123,
        "reject out-of-range extraction transactionally");
  check(!bitfieldkit::extract(0, 0, 0, out) && out == 123, "reject zero width");
  check(!bitfieldkit::insert(0, 60, 8, 1, out) && out == 123, "reject crossing boundary");
  check(!bitfieldkit::insert(0, 0, 3, 8, out) && out == 123, "reject oversized field");
  return failures == 0 ? 0 : 1;
}
