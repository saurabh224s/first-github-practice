#include "radixkit/radixkit.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: radixkit-cli <signed-decimal-integer> <base-2-to-36>\n";
        return 2;
    }
    std::int64_t value{};
    const std::string number(argv[1]);
    const auto parsed = std::from_chars(number.data(), number.data() + number.size(), value);
    if (parsed.ec != std::errc{} || parsed.ptr != number.data() + number.size()) {
        std::cerr << "Invalid signed 64-bit decimal integer.\n";
        return 2;
    }
    unsigned base{};
    const std::string base_text(argv[2]);
    const auto base_result = std::from_chars(base_text.data(), base_text.data() + base_text.size(), base);
    if (base_result.ec != std::errc{} || base_result.ptr != base_text.data() + base_text.size() ||
        base < 2 || base > 36) {
        std::cerr << "Base must be an integer from 2 to 36.\n";
        return 2;
    }
    try {
        std::cout << radixkit::format(value, base) << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "radixkit: " << error.what() << '\n';
        return 2;
    }
}
