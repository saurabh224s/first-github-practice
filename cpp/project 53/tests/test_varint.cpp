#include "varint/varint.hpp"
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>
int main() {
  unsigned failures=0, checks=0;
  const auto check=[&](bool ok,const char* name){++checks;if(!ok){++failures;std::cerr<<"FAIL: "<<name<<'\n';}};
  const auto roundtrip=[&](std::uint64_t n){const auto b=varint::encode_u64(n);std::uint64_t out=999;return varint::decode_u64(b,out)&&out==n;};
  check(roundtrip(0),"zero");
  check(roundtrip(1),"one");
  check(roundtrip(127),"one-byte boundary");
  check(roundtrip(128),"two-byte boundary");
  check(roundtrip(16384),"three-byte boundary");
  check(roundtrip( std::numeric_limits<std::uint64_t>::max()),"uint64 maximum");
  check(varint::encode_u64(300)==std::vector<std::uint8_t>({0xac,0x02}),"known LEB128 vector");
  std::uint64_t out=77;
  check(!varint::decode_u64(std::span<const std::uint8_t>{},out)&&out==77,"empty input preserves output");
  const std::array<std::uint8_t,1> incomplete{0x80};
  check(!varint::decode_u64(incomplete,out)&&out==77,"unterminated input preserves output");
  const std::array<std::uint8_t,10> overflow{0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0x02};
  check(!varint::decode_u64(overflow,out)&&out==77,"tenth-byte overflow");
  const std::array<std::uint8_t,2> trailing{0x01,0x00};
  check(!varint::decode_u64(trailing,out)&&out==77,"trailing bytes rejected");
  const std::array<std::uint8_t,2> overlong{0x80,0x00};
  check(!varint::decode_u64(overlong,out)&&out==77,"non-canonical overlong encoding rejected");
  const std::array<std::uint8_t,10> continuation{0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80};
  check(!varint::decode_u64(continuation,out)&&out==77,"ten continuation bytes rejected");
  if(failures==0) std::cout<<checks<<" checks passed\n";
  return failures?1:0;
}
