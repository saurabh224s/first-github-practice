#include "alignkit/align.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string_view>
#include <system_error>
namespace {
bool parse(std::string_view token, std::uint64_t& value) {
    const auto [end, error] = std::from_chars(token.data(), token.data() + token.size(), value);
    return !token.empty() && error == std::errc{} && end == token.data() + token.size();
}
}
int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "usage: alignkit <up|down|check> <value> <power-of-two-alignment>\n";
        return 2;
    }
    std::uint64_t value{}, alignment{};
    if (!parse(argv[2], value) || !parse(argv[3], alignment)) {
        std::cerr << "error: expected unsigned 64-bit decimal integers\n";
        return 2;
    }
    const std::string_view operation{argv[1]};
    if (operation == "check") {
        if (alignment == 0U || (alignment & (alignment - 1U)) != 0U) {
            std::cerr << "error: alignment must be a nonzero power of two\n";
            return 2;
        }
        std::cout << (alignkit::is_aligned(value, alignment) ? "yes" : "no") << '\n';
        return 0;
    }
    const auto result = operation == "up" ? alignkit::align_up(value, alignment)
                      : operation == "down" ? alignkit::align_down(value, alignment)
                      : std::optional<std::uint64_t>{};
    if (!result) {
        std::cerr << "error: invalid operation/alignment or align-up overflow\n";
        return 2;
    }
    std::cout << *result << '\n';
    return 0;
}
