#include "filestamp.hpp"
#include <array>
#include <istream>
#include <stdexcept>
namespace filestamp {
namespace {
constexpr std::uint64_t offset_basis = 14695981039346656037ULL;
constexpr std::uint64_t prime = 1099511628211ULL;
}
Digest fingerprint(std::istream& input) {
    Digest result{offset_basis, 0};
    std::array<char, 8192> buffer{};
    while (input) {
        input.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const auto count = input.gcount();
        for (std::streamsize i = 0; i < count; ++i) {
            const auto byte = static_cast<unsigned char>(buffer[static_cast<std::size_t>(i)]);
            result.hash ^= byte;
            result.hash *= prime;
            if (result.bytes == UINT64_MAX) throw std::overflow_error("input byte count exceeds uint64_t capacity");
            ++result.bytes;
        }
    }
    if (input.bad()) throw std::runtime_error("failed while reading input stream");
    return result;
}
std::string to_hex(std::uint64_t value) {
    constexpr char digits[] = "0123456789abcdef";
    std::string output(16, '0');
    for (std::size_t i = 0; i < output.size(); ++i) {
        const auto shift = static_cast<unsigned>((output.size() - 1U - i) * 4U);
        output[i] = digits[(value >> shift) & 0x0fU];
    }
    return output;
}
} // namespace filestamp
