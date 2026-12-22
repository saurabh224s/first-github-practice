#include "byteorder/byteorder.hpp"

#include <charconv>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

bool parse_order(std::string_view text, byteorder::Order& order) {
  if (text == "be") {
    order = byteorder::Order::big;
    return true;
  }
  if (text == "le") {
    order = byteorder::Order::little;
    return true;
  }
  return false;
}

int hex_value(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

bool parse_hex(std::string_view text, std::vector<std::uint8_t>& bytes) {
  if (text.empty() || text.size() % 2 != 0 || text.size() > 16) return false;
  std::vector<std::uint8_t> parsed;
  parsed.reserve(text.size() / 2);
  for (std::size_t i = 0; i < text.size(); i += 2) {
    const int high = hex_value(text[i]);
    const int low = hex_value(text[i + 1]);
    if (high < 0 || low < 0) return false;
    parsed.push_back(static_cast<std::uint8_t>((high << 4) | low));
  }
  bytes = std::move(parsed);
  return true;
}

void usage() {
  std::cerr << "Usage:\n"
            << "  byteorder encode <unsigned-decimal> <be|le>\n"
            << "  byteorder decode <hex-bytes> <be|le>\n";
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 4) {
    usage();
    return 2;
  }

  byteorder::Order order{};
  if (!parse_order(argv[3], order)) {
    std::cerr << "error: order must be be or le\n";
    return 2;
  }

  const std::string_view command(argv[1]);
  if (command == "encode") {
    std::uint64_t value = 0;
    const std::string_view number(argv[2]);
    const auto result = std::from_chars(number.data(), number.data() + number.size(), value);
    if (number.empty() || result.ec != std::errc{} ||
        result.ptr != number.data() + number.size()) {
      std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
      return 2;
    }
    const auto bytes = byteorder::encode(value, order);
    for (const auto byte : bytes) {
      std::cout << std::hex << std::setfill('0') << std::setw(2)
                << static_cast<unsigned>(byte);
    }
    std::cout << '\n';
    return 0;
  }

  if (command == "decode") {
    std::vector<std::uint8_t> bytes;
    if (!parse_hex(argv[2], bytes)) {
      std::cerr << "error: expected 1 to 8 bytes as an even-length hexadecimal string\n";
      return 2;
    }
    std::uint64_t value = 0;
    std::string error;
    if (!byteorder::decode(bytes, order, value, error)) {
      std::cerr << "error: " << error << '\n';
      return 2;
    }
    std::cout << value << '\n';
    return 0;
  }

  usage();
  return 2;
}
