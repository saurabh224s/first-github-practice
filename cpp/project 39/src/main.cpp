#include "bitfieldkit/bit_field.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
namespace {
bool parse_u64(const std::string_view text, std::uint64_t& value) {
  if (text.empty() || text.front() == '-') return false;
  const auto parsed = std::from_chars(text.data(), text.data() + text.size(), value);
  return parsed.ec == std::errc{} && parsed.ptr == text.data() + text.size();
}
bool parse_unsigned(const std::string_view text, unsigned& value) {
  std::uint64_t parsed = 0;
  if (!parse_u64(text, parsed) || parsed > 64U) return false;
  value = static_cast<unsigned>(parsed);
  return true;
}
void usage() {
  std::cerr << "Usage: bitfieldkit extract <value> <offset> <width>\n"
               "       bitfieldkit insert <value> <offset> <width> <field>\n";
}
}
int main(const int argc, char** argv) {
  if (argc == 5 && std::string_view(argv[1]) == "extract") {
    std::uint64_t value = 0, result = 0;
    unsigned offset = 0, width = 0;
    if (!parse_u64(argv[2], value) || !parse_unsigned(argv[3], offset) ||
        !parse_unsigned(argv[4], width) ||
        !bitfieldkit::extract(value, offset, width, result)) {
      std::cerr << "error: invalid value, offset, or width (range must fit 64 bits)\n";
      return 2;
    }
    std::cout << result << '\n';
    return 0;
  }
  if (argc == 6 && std::string_view(argv[1]) == "insert") {
    std::uint64_t value = 0, field = 0, result = 0;
    unsigned offset = 0, width = 0;
    if (!parse_u64(argv[2], value) || !parse_unsigned(argv[3], offset) ||
        !parse_unsigned(argv[4], width) || !parse_u64(argv[5], field) ||
        !bitfieldkit::insert(value, offset, width, field, result)) {
      std::cerr << "error: invalid value, offset, width, or field (field must fit)\n";
      return 2;
    }
    std::cout << result << '\n';
    return 0;
  }
  usage();
  return 2;
}
