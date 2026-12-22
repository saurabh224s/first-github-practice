#include "adler32kit/adler32.hpp"
#include <array>
#include <cstddef>
#include <iostream>
#include <span>
#include <string_view>
namespace {
int failures = 0;
void check(const bool condition, const char* name) {
  if (condition) std::cout << "PASS " << name << '\n';
  else { std::cerr << "FAIL " << name << '\n'; ++failures; }
}
std::span<const std::byte> as_bytes(const std::string_view text) {
  return {reinterpret_cast<const std::byte*>(text.data()), text.size()};
}
}
int main() {
  check(adler32kit::checksum(as_bytes("")) == 0x00000001U, "empty input vector");
  check(adler32kit::checksum(as_bytes("Wikipedia")) == 0x11E60398U, "RFC 1950 Wikipedia vector");
  check(adler32kit::checksum(as_bytes("123456789")) == 0x091E01DEU, "numeric input vector");
  check(adler32kit::checksum(as_bytes("hello")) == 0x062C0215U, "hello vector");
  const std::array<std::byte, 4> binary{std::byte{0}, std::byte{0xff}, std::byte{0x10}, std::byte{0x80}};
  check(adler32kit::checksum(binary) == adler32kit::update(1U, binary), "binary byte span");
  const auto all = as_bytes("Wikipedia");
  check(adler32kit::update(adler32kit::update(1U, all.first(4)), all.subspan(4)) == adler32kit::checksum(all), "incremental chunks equal one-shot");
  check(adler32kit::update(1U, {}) == 1U, "empty update preserves initial state");
  check(failures == 0, "all regression checks");
  return failures == 0 ? 0 : 1;
}
