#include "bithamming/hamming.hpp"

#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <system_error>

namespace {

bool parse_u64(const std::string_view text, std::uint64_t& value) {
    if (text.empty()) {
        return false;
    }
    const auto result = std::from_chars(text.data(), text.data() + text.size(), value, 10);
    return result.ec == std::errc{} && result.ptr == text.data() + text.size();
}

} // namespace

int main(const int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "usage: bithamming <unsigned-a> <unsigned-b>\n";
        return 2;
    }

    std::uint64_t lhs = 0;
    std::uint64_t rhs = 0;
    if (!parse_u64(argv[1], lhs) || !parse_u64(argv[2], rhs)) {
        std::cerr << "error: both values must be unsigned 64-bit decimal integers\n";
        return 2;
    }

    std::cout << bithamming::distance(lhs, rhs) << '\n';
    return 0;
}
