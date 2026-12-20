#pragma once
#include <array>
#include <cstdint>
#include <iosfwd>
namespace bytesketch {
struct Statistics {
    std::uint64_t total_bytes{};
    std::uint64_t printable_ascii{};
    std::uint64_t whitespace_ascii{};
    std::uint64_t zero_bytes{};
    std::array<std::uint64_t, 256> frequencies{};
    double entropy_bits_per_byte{};
};
[[nodiscard]] Statistics analyze(std::istream& input);
}  // namespace bytesketch
