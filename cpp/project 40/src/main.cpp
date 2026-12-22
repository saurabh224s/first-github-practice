#include "bitrun/bit_runs.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "usage: bitrun <unsigned-decimal-value>\n";
    return 2;
  }
  const std::string_view input{argv[1]};
  std::uint64_t value{};
  const auto parsed = std::from_chars(input.data(), input.data() + input.size(), value);
  if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size()) {
    std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
    return 2;
  }
  const auto stats = bitrun::analyze(value);
  std::cout << "longest_ones=" << stats.longest_ones
            << " longest_zeros=" << stats.longest_zeros
            << " one_runs=" << stats.one_runs
            << " zero_runs=" << stats.zero_runs << '\n';
  return 0;
}
