#include "bitwindow/bit_window.hpp"

#include <charconv>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <system_error>

namespace {

bool parse_unsigned(std::string_view text, unsigned& value) {
    if (text.empty()) {
        return false;
    }
    unsigned parsed = 0;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), parsed);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) {
        return false;
    }
    value = parsed;
    return true;
}

void print_mask(std::uint64_t mask) {
    std::cout << "0x" << std::hex << std::nouppercase << std::setw(16)
              << std::setfill('0') << mask << '\n';
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 3 && std::string_view(argv[1]) == "low") {
        unsigned width = 0;
        if (!parse_unsigned(argv[2], width)) {
            std::cerr << "error: width must be an unsigned decimal integer\n";
            return 2;
        }
        const auto mask = bitwindow::low_mask(width);
        if (!mask) {
            std::cerr << "error: width must be between 1 and 64\n";
            return 2;
        }
        print_mask(*mask);
        return 0;
    }

    if (argc == 4 && std::string_view(argv[1]) == "range") {
        unsigned first = 0;
        unsigned width = 0;
        if (!parse_unsigned(argv[2], first) || !parse_unsigned(argv[3], width)) {
            std::cerr << "error: first and width must be unsigned decimal integers\n";
            return 2;
        }
        const auto mask = bitwindow::range_mask(first, width);
        if (!mask) {
            std::cerr << "error: range must fit within bits 0 through 63 and width must be positive\n";
            return 2;
        }
        print_mask(*mask);
        return 0;
    }

    std::cerr << "usage: bitwindow low WIDTH | bitwindow range FIRST WIDTH\n";
    return 2;
}
