#include "bitcountkit/bit_count.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
namespace {
bool parse_u64(const std::string_view text, std::uint64_t& value) {
  if (text.empty() || text.front() == '-') return false;
  const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
  return result.ec == std::errc{} && result.ptr == text.data() + text.size();
}
void usage() {
  std::cerr << "Usage: bitcountkit <unsigned-decimal-integer>\n";
}
}
int main(int argc, char** argv) {
  if (argc != 2) { usage(); return 2; }
  std::uint64_t value = 0;
  if (!parse_u64(argv[1], value)) {
    std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
    return 2;
  }
  std::cout << "value=" << value
            << " set_bits=" << bitcountkit::count_set_bits(value)
            << " leading_zeros=" << bitcountkit::count_leading_zeros(value)
            << " trailing_zeros=" << bitcountkit::count_trailing_zeros(value) << '\n';
}
