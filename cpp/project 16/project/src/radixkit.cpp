#include "radixkit/radixkit.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>
namespace radixkit {
std::string format(std::int64_t value, unsigned base) {
    if (base < 2 || base > 36) throw std::invalid_argument("base must be between 2 and 36");
    constexpr char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    std::uint64_t magnitude = value < 0
        ? static_cast<std::uint64_t>(-(value + 1)) + 1U
        : static_cast<std::uint64_t>(value);
    std::array<char, 65> buffer{};
    std::size_t position = buffer.size();
    do {
        const auto remainder = static_cast<unsigned>(magnitude % base);
        buffer[--position] = digits[remainder];
        magnitude /= base;
    } while (magnitude != 0);
    if (value < 0) buffer[--position] = '-';
    return std::string(buffer.data() + position, buffer.size() - position);
}
}
