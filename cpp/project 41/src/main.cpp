#include "bitrotate/bit_rotate.hpp"

#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <system_error>

namespace {
bool parse_u64(std::string_view text, std::uint64_t& value) {
    if (text.empty()) return false;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    return result.ec == std::errc{} && result.ptr == text.data() + text.size();
}
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "usage: bitrotatekit <left|right|reverse|byteswap> <uint64>\n";
        return 2;
    }
    std::uint64_t value = 0;
    if (!parse_u64(argv[2], value)) {
        std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
        return 2;
    }
    const std::string_view operation(argv[1]);
    if (operation == "left") value = bitrotate::rotate_left(value, 1U);
    else if (operation == "right") value = bitrotate::rotate_right(value, 1U);
    else if (operation == "reverse") value = bitrotate::reverse_bits(value);
    else if (operation == "byteswap") value = bitrotate::byte_swap(value);
    else {
        std::cerr << "error: unknown operation\n";
        return 2;
    }
    std::cout << value << '\n';
    return 0;
}
