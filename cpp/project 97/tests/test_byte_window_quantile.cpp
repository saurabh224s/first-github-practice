#include "codec/byte_position_select.hpp"
#include "codec/byte_window_quantile.hpp"
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string_view>
namespace {
int checks = 0;
void check(bool ok, std::string_view message) {
    ++checks;
    if (!ok) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
}
int main() {
    constexpr std::array<std::uint8_t, 9> sample{
        0x2A,0x10,0x2A,0xFF,0x10,0x2A,0x00,0xFF,0x2A};
    const auto index = codec::build_position_index(sample);
    check(codec::byte_quantile_in_window(index,2,8,0)==0x00,"rank zero");
    check(codec::byte_quantile_in_window(index,2,8,1)==0x10,"first duplicate");
    check(codec::byte_quantile_in_window(index,2,8,2)==0x2A,"second sorted position after duplicate boundary");
    check(codec::byte_quantile_in_window(index,2,8,3)==0x2A,"middle rank");
    check(codec::byte_quantile_in_window(index,2,8,4)==0xFF,"upper rank");
    check(codec::byte_quantile_in_window(index,2,8,5)==0xFF,"last valid rank");
    check(!codec::byte_quantile_in_window(index,2,8,6),"rank equals size");
    check(!codec::byte_quantile_in_window(index,2,8,100),"rank too large");
    check(codec::byte_quantile_in_window(index,0,9,0)==0x00,"full min");
    check(codec::byte_quantile_in_window(index,0,9,8)==0xFF,"full max");
    check(codec::byte_quantile_in_window(index,0,9,4)==0x2A,"full middle");
    check(codec::byte_quantile_in_window(index,6,7,0)==0x00,"singleton");
    check(!codec::byte_quantile_in_window(index,6,7,1),"singleton overflow");
    check(!codec::byte_quantile_in_window(index,3,3,0),"empty window");
    check(!codec::byte_quantile_in_window(index,8,2,0),"reversed window");
    check(!codec::byte_quantile_in_window(index,100,200,0),"outside window");
    check(codec::byte_quantile_in_window(index,2,200,5)==0xFF,"clamped end");
    check(codec::byte_quantile_in_window(index,0,2,1)==0x2A,"prefix");
    constexpr std::array<std::uint8_t,6> bytes{0xFF,0x00,0x80,0x01,0x7F,0x02};
    const auto unsigned_index=codec::build_position_index(bytes);
    check(codec::byte_quantile_in_window(unsigned_index,0,6,4)==0x80,"unsigned 0x80");
    check(codec::byte_quantile_in_window(unsigned_index,0,6,5)==0xFF,"unsigned 0xFF");
    constexpr std::array<std::uint8_t,0> none{};
    const auto empty_index=codec::build_position_index(none);
    check(!codec::byte_quantile_in_window(empty_index,0,0,0),"empty input");
    std::cout << checks << " checks passed\n";
}
