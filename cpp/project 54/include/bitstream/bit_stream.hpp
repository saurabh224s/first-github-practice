#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace bitstream {

class BitWriter {
public:
    void write_bits(std::uint64_t value, unsigned width);
    const std::vector<std::uint8_t>& bytes() const noexcept { return bytes_; }
    std::size_t bit_size() const noexcept { return bit_size_; }

private:
    std::vector<std::uint8_t> bytes_;
    std::size_t bit_size_{0};
};

class BitReader {
public:
    BitReader(const std::vector<std::uint8_t>& bytes, std::size_t bit_size);
    bool read_bits(unsigned width, std::uint64_t& value) noexcept;
    std::size_t position() const noexcept { return position_; }
    std::size_t remaining() const noexcept { return bit_size_ - position_; }

private:
    const std::vector<std::uint8_t>& bytes_;
    std::size_t bit_size_;
    std::size_t position_{0};
};

} // namespace bitstream
