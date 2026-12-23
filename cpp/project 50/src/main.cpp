#include "bitgap/bit_gap.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "usage: bitgap UNSIGNED_INTEGER\n";
    return 2;
  }
  const std::string_view input{argv[1]};
  std::uint64_t value{};
  const auto result = std::from_chars(input.data(), input.data() + input.size(), value);
  if (result.ec != std::errc{} || result.ptr != input.data() + input.size()) {
    std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
    return 2;
  }
  std::cout << bitgap::longest_binary_gap(value) << '\n';
}
