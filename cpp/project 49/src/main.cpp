#include "bitrank/bit_rank.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
namespace {
bool parse(std::string_view s, std::uint64_t& out) {
    if (s.empty() || s.front() == '-') return false;
    const auto r = std::from_chars(s.data(), s.data()+s.size(), out);
    return r.ec == std::errc{} && r.ptr == s.data()+s.size();
}
bool parse_index(std::string_view s, unsigned& out) {
    std::uint64_t n{};
    if (!parse(s,n) || n > 0xffffffffULL) return false;
    out=static_cast<unsigned>(n); return true;
}
}
int main(int argc, char** argv) {
    if (argc != 4) { std::cerr << "usage: bitrank rank VALUE POSITION | select VALUE ORDINAL\n"; return 2; }
    std::uint64_t value{}; unsigned index{};
    if (!parse(argv[2],value) || !parse_index(argv[3],index)) { std::cerr << "invalid unsigned integer\n"; return 2; }
    const std::string_view op=argv[1];
    if (op=="rank") {
        auto result=bitrank::rank_inclusive(value,index);
        if (!result) { std::cerr << "position must be 0..63\n"; return 2; }
        std::cout << *result << '\n'; return 0;
    }
    if (op=="select") {
        auto result=bitrank::select(value,index);
        if (!result) { std::cerr << "ordinal does not exist\n"; return 2; }
        std::cout << *result << '\n'; return 0;
    }
    std::cerr << "unknown operation\n"; return 2;
}
