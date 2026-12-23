#include "bitstream/bit_stream.hpp"

#include <limits>
#include <stdexcept>

namespace bitstream {

void BitWriter::write_bits(std::uint64_t value, unsigned width) {
    if (width > 64) throw std::invalid_argument("width must be between 0 and 64");
    if (width < 64 && (value >> width) != 0)
        throw std::invalid_argument("value does not fit requested width");

    for (unsigned i = 0; i < width; ++i) {
        const unsigned shift = width - 1U - i;
        const bool bit = ((value >> shift) & 1U) != 0;
        const std::size_t byte_index = bit_size_ / 8U;
        const unsigned bit_index = static_cast<unsigned>(bit_size_ % 8U);
        if (byte_index == bytes_.size()) bytes_.push_back(0);
        if (bit) bytes_[byte_index] |= static_cast<std::uint8_t>(1U << (7U - bit_index));
        ++bit_size_;
    }
}

BitReader::BitReader(const std::vector<std::uint8_t>& bytes, std::size_t bit_size)
    : bytes_(bytes), bit_size_(bit_size) {
    if (bit_size > bytes.size() * 8U)
        throw std::invalid_argument("bit size exceeds available bytes");
}

bool BitReader::read_bits(unsigned width, std::uint64_t& value) noexcept {
    if (width > 64 || width > remaining()) return false;
    std::uint64_t result = 0;
    for (unsigned i = 0; i < width; ++i) {
        const std::size_t absolute = position_ + i;
        const unsigned bit_index = static_cast<unsigned>(absolute % 8U);
        const bool bit = ((bytes_[absolute / 8U] >> (7U - bit_index)) & 1U) != 0;
        result = (result << 1U) | static_cast<std::uint64_t>(bit);
    }
    position_ += width;
    value = result;
    return true;
}

} // namespace bitstream
