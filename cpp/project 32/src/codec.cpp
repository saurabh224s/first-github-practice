#include "uricodec/codec.hpp"
#include <utility>

namespace uricodec {
namespace {
bool unreserved(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_' || c == '~';
}
int hex_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}
}

std::string encode_component(std::string_view input) {
    constexpr char digits[] = "0123456789ABCDEF";
    std::string output;
    output.reserve(input.size());
    for (unsigned char c : input) {
        if (unreserved(c)) {
            output.push_back(static_cast<char>(c));
        } else {
            output.push_back('%');
            output.push_back(digits[c >> 4]);
            output.push_back(digits[c & 0x0F]);
        }
    }
    return output;
}

bool decode_component(std::string_view input, std::string& output, std::string& error) {
    std::string decoded;
    decoded.reserve(input.size());
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (input[i] != '%') {
            decoded.push_back(input[i]);
            continue;
        }
        if (i + 2 >= input.size()) {
            error = "incomplete percent escape at byte " + std::to_string(i);
            return false;
        }
        const int high = hex_value(input[i + 1]);
        const int low = hex_value(input[i + 2]);
        if (high < 0 || low < 0) {
            error = "invalid hexadecimal escape at byte " + std::to_string(i);
            return false;
        }
        decoded.push_back(static_cast<char>((high << 4) | low));
        i += 2;
    }
    output = std::move(decoded);
    error.clear();
    return true;
}
}
