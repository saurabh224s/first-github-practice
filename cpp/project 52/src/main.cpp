#include "bitmirror/bit_mirror.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
int main(int argc, char** argv) {
  if (argc != 3) { std::cerr << "usage: bitmirror VALUE WIDTH\n"; return 2; }
  std::uint64_t value{};
  unsigned width{};
  const std::string_view v(argv[1]), w(argv[2]);
  const auto a = std::from_chars(v.data(), v.data() + v.size(), value);
  const auto b = std::from_chars(w.data(), w.data() + w.size(), width);
  if (a.ec != std::errc{} || a.ptr != v.data() + v.size() || b.ec != std::errc{} || b.ptr != w.data() + w.size() || width == 0 || width > 64) {
    std::cerr << "error: VALUE must be uint64 and WIDTH must be 1..64\n"; return 2;
  }
  try { std::cout << bitmirror::reverse_low_bits(value, width) << '\n'; }
  catch (const std::exception& e) { std::cerr << "error: " << e.what() << '\n'; return 2; }
}
