#include "bitbounds/bit_bounds.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "usage: bitbounds <is|floor|ceil> <uint64>\n";
        return 2;
    }
    std::uint64_t value{};
    const std::string_view input{argv[2]};
    const auto parsed = std::from_chars(input.data(), input.data() + input.size(), value);
    if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size()) {
        std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
        return 2;
    }
    const std::string_view operation{argv[1]};
    if (operation == "is") {
        std::cout << (bitbounds::is_power_of_two(value) ? "yes" : "no") << '\n';
        return 0;
    }
    const auto result = operation == "floor" ? bitbounds::floor_power_of_two(value)
                       : operation == "ceil" ? bitbounds::ceil_power_of_two(value)
                       : std::optional<std::uint64_t>{};
    if (!result) {
        std::cerr << "error: zero, overflow, or unknown operation\n";
        return 2;
    }
    std::cout << *result << '\n';
    return 0;
}
