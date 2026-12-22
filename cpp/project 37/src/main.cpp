#include "adler32kit/adler32.hpp"
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <span>
#include <string_view>
int main(int argc, char* argv[]) {
  if (argc != 2) { std::cerr << "Usage: adler32kit <text>\n"; return 2; }
  const std::string_view input{argv[1]};
  const auto* data = reinterpret_cast<const std::byte*>(input.data());
  const auto bytes = std::span<const std::byte>{data, input.size()};
  std::cout << std::uppercase << std::hex << std::setfill('0')
            << std::setw(8) << adler32kit::checksum(bytes) << '\n';
  return 0;
}
