#include "bitparity/bit_parity.hpp"

#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <system_error>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: bitparity <unsigned-decimal>\n";
        return 2;
    }

    const std::string_view token{argv[1]};
    std::uint64_t value{};
    const auto [end, error] =
        std::from_chars(token.data(), token.data() + token.size(), value);

    if (token.empty() || error != std::errc{} ||
        end != token.data() + token.size()) {
        std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
        return 2;
    }

    std::cout << (bitparity::has_odd_parity(value) ? "odd" : "even") << '\n';
    return 0;
}
