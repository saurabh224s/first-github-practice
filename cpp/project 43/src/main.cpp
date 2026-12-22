#include "bitflagkit/bit_flag.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <system_error>
namespace {
template <typename T>
bool parse(std::string_view token, T& value) {
    const auto [end, error] = std::from_chars(token.data(), token.data() + token.size(), value);
    return !token.empty() && error == std::errc{} && end == token.data() + token.size();
}
}
int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "usage: bitflagkit <set|clear|toggle|test> <unsigned-value> <position-0-to-63>\n";
        return 2;
    }
    std::uint64_t value{};
    unsigned position{};
    if (!parse(std::string_view{argv[2]}, value) ||
        !parse(std::string_view{argv[3]}, position) || position >= 64U) {
        std::cerr << "error: expected uint64 value and bit position in [0, 63]\n";
        return 2;
    }
    const std::string_view operation{argv[1]};
    if (operation == "set" || operation == "clear" || operation == "toggle") {
        const auto result = operation == "set" ? bitflagkit::set_bit(value, position)
            : operation == "clear" ? bitflagkit::clear_bit(value, position)
            : bitflagkit::toggle_bit(value, position);
        std::cout << *result << '\n';
        return 0;
    }
    if (operation == "test") {
        std::cout << (*bitflagkit::test_bit(value, position) ? "set" : "clear") << '\n';
        return 0;
    }
    std::cerr << "error: unknown operation\n";
    return 2;
}
