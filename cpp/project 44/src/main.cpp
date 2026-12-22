#include "bitscankit/bit_scan.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <system_error>
namespace {
bool parse(std::string_view token, std::uint64_t& value) {
    const auto [end, error] = std::from_chars(token.data(), token.data() + token.size(), value);
    return !token.empty() && error == std::errc{} && end == token.data() + token.size();
}
}
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "usage: bitscankit <first-set|first-clear|list> <unsigned-value>\n";
        return 2;
    }
    std::uint64_t value{};
    if (!parse(argv[2], value)) {
        std::cerr << "error: expected an unsigned 64-bit decimal integer\n";
        return 2;
    }
    const std::string_view operation{argv[1]};
    if (operation == "first-set" || operation == "first-clear") {
        const auto result = operation == "first-set"
            ? bitscankit::first_set_bit(value) : bitscankit::first_clear_bit(value);
        if (result) std::cout << *result << '\n';
        else std::cout << "none\n";
        return 0;
    }
    if (operation == "list") {
        const auto positions = bitscankit::set_bit_positions(value);
        if (positions.empty()) {
            std::cout << "none\n";
        } else {
            for (std::size_t i = 0; i < positions.size(); ++i) {
                if (i != 0U) std::cout << ',';
                std::cout << positions[i];
            }
            std::cout << '\n';
        }
        return 0;
    }
    std::cerr << "error: unknown operation\n";
    return 2;
}
