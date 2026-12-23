#include "bitreverse/bit_reverse.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
int main(int argc, char** argv) {
  if (argc != 2) { std::cerr << "usage: bitreverse <uint64>\n"; return 2; }
  const std::string_view input{argv[1]};
  std::uint64_t value{};
  const auto [end, error] = std::from_chars(input.data(), input.data()+input.size(), value);
  if (error != std::errc{} || end != input.data()+input.size()) {
    std::cerr << "error: expected an unsigned 64-bit decimal integer\n"; return 2;
  }
  std::cout << bitreverse::reverse_bits(value) << '\n';
  return 0;
}
