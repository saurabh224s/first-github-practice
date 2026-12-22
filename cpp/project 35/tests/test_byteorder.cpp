#include "byteorder/byteorder.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

namespace {
int failures = 0;
void check(bool condition, const char* name) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << name << '\n';
  }
}
}

int main() {
  using byteorder::Order;
  constexpr std::uint64_t value = 0x0102030405060708ULL;
  const std::array<std::uint8_t, 8> big{1, 2, 3, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> little{8, 7, 6, 5, 4, 3, 2, 1};

  check(byteorder::encode(value, Order::big) == std::vector<std::uint8_t>(big.begin(), big.end()),
        "big-endian encoding");
  check(byteorder::encode(value, Order::little) ==
            std::vector<std::uint8_t>(little.begin(), little.end()),
        "little-endian encoding");

  std::uint64_t decoded = 0;
  std::string error;
  check(byteorder::decode(big, Order::big, decoded, error) && decoded == value,
        "big-endian decoding");
  check(byteorder::decode(little, Order::little, decoded, error) && decoded == value,
        "little-endian decoding");

  const std::array<std::uint8_t, 2> short_big{0x12, 0x34};
  check(byteorder::decode(short_big, Order::big, decoded, error) && decoded == 0x1234,
        "short big-endian value");
  const std::array<std::uint8_t, 2> short_little{0x34, 0x12};
  check(byteorder::decode(short_little, Order::little, decoded, error) && decoded == 0x1234,
        "short little-endian value");

  check(byteorder::encode(0, Order::big) == std::vector<std::uint8_t>(8, 0),
        "zero encoding");
  check(byteorder::encode(UINT64_MAX, Order::little) ==
            std::vector<std::uint8_t>(8, 0xff),
        "maximum value encoding");

  decoded = 77;
  const std::array<std::uint8_t, 0> empty{};
  check(!byteorder::decode(empty, Order::big, decoded, error) && decoded == 77 &&
            !error.empty(),
        "empty input rejected transactionally");

  const std::array<std::uint8_t, 9> too_long{};
  check(!byteorder::decode(too_long, Order::little, decoded, error) && decoded == 77,
        "more than eight bytes rejected transactionally");

  if (failures != 0) {
    std::cerr << failures << " test(s) failed\n";
    return 1;
  }
  std::cout << "10 checks passed\n";
  return 0;
}
