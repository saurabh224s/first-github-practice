#include "varint/varint.hpp"
#include <charconv>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <vector>
int main(int argc, char** argv) {
  if (argc != 3) { std::cerr << "usage: varintkit encode|decode VALUE_OR_HEX\n"; return 2; }
  const std::string_view op(argv[1]), input(argv[2]);
  if (op == "encode") {
    std::uint64_t value{};
    const auto [p, ec] = std::from_chars(input.data(), input.data()+input.size(), value);
    if (ec != std::errc{} || p != input.data()+input.size()) { std::cerr << "invalid uint64\n"; return 2; }
    const auto bytes = varint::encode_u64(value);
    for (std::size_t i=0; i<bytes.size(); ++i) {
      if (i) std::cout << ' ';
      std::cout << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << static_cast<unsigned>(bytes[i]);
    }
    std::cout << '\n';
    return 0;
  }
  if (op == "decode") {
    if (input.empty() || input.size()%2 != 0) { std::cerr << "hex must contain byte pairs\n"; return 2; }
    std::vector<std::uint8_t> bytes;
    for (std::size_t i=0; i<input.size(); i+=2) {
      unsigned value{};
      const auto [p, ec] = std::from_chars(input.data()+i, input.data()+i+2, value, 16);
      if (ec != std::errc{} || p != input.data()+i+2 || value > 255) { std::cerr << "invalid hex byte\n"; return 2; }
      bytes.push_back(static_cast<std::uint8_t>(value));
    }
    std::uint64_t value{};
    if (!varint::decode_u64(bytes, value)) { std::cerr << "malformed or overflowing varint\n"; return 2; }
    std::cout << value << '\n';
    return 0;
  }
  std::cerr << "operation must be encode or decode\n";
  return 2;
}
