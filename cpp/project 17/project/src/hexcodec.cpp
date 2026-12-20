#include "hexcodec/hexcodec.hpp"
#include <stdexcept>
namespace hexcodec {
namespace {
int nibble(char value) {
    if (value >= '0' && value <= '9') return value - '0';
    if (value >= 'a' && value <= 'f') return value - 'a' + 10;
    if (value >= 'A' && value <= 'F') return value - 'A' + 10;
    return -1;
}
}
std::string encode(std::string_view bytes) {
    constexpr char digits[] = "0123456789abcdef";
    std::string result;
    result.reserve(bytes.size() * 2);
    for (unsigned char byte : bytes) {
        result.push_back(digits[byte >> 4]);
        result.push_back(digits[byte & 0x0f]);
    }
    return result;
}
std::string decode(std::string_view hex) {
    if (hex.size() % 2 != 0) throw std::invalid_argument("hex input must contain an even number of digits");
    std::string result;
    result.reserve(hex.size() / 2);
    for (std::size_t index = 0; index < hex.size(); index += 2) {
        const int high = nibble(hex[index]);
        const int low = nibble(hex[index + 1]);
        if (high < 0 || low < 0) throw std::invalid_argument("invalid hexadecimal digit at byte pair " + std::to_string(index / 2));
        result.push_back(static_cast<char>((high << 4) | low));
    }
    return result;
}
}
