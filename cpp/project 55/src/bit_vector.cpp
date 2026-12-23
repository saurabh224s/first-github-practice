#include "bitvector/bit_vector.hpp"
#include <bit>
#include <stdexcept>

namespace bitvector {
BitVector::BitVector(std::size_t bit_count)
    : bit_count_(bit_count),
      words_(bit_count / 64U + (bit_count % 64U != 0U ? 1U : 0U), 0U) {}

std::size_t BitVector::size() const noexcept { return bit_count_; }

void BitVector::check_index(std::size_t index) const {
    if (index >= bit_count_) throw std::out_of_range("bit index out of range");
}

void BitVector::set(std::size_t index) {
    check_index(index);
    words_[index / 64U] |= (std::uint64_t{1} << (index % 64U));
}
void BitVector::reset(std::size_t index) {
    check_index(index);
    words_[index / 64U] &= ~(std::uint64_t{1} << (index % 64U));
}
void BitVector::flip(std::size_t index) {
    check_index(index);
    words_[index / 64U] ^= (std::uint64_t{1} << (index % 64U));
}
bool BitVector::test(std::size_t index) const {
    check_index(index);
    return (words_[index / 64U] & (std::uint64_t{1} << (index % 64U))) != 0U;
}
std::size_t BitVector::count() const noexcept {
    std::size_t total = 0;
    for (const auto word : words_) total += static_cast<std::size_t>(std::popcount(word));
    return total;
}
std::optional<std::size_t> BitVector::find_first() const noexcept {
    for (std::size_t i = 0; i < words_.size(); ++i) {
        if (words_[i] != 0U) {
            const auto index = i * 64U + static_cast<std::size_t>(std::countr_zero(words_[i]));
            if (index < bit_count_) return index;
        }
    }
    return std::nullopt;
}
std::optional<std::size_t> BitVector::find_next(std::size_t after) const noexcept {
    if (after >= bit_count_ || after == bit_count_ - 1U) return std::nullopt;
    const std::size_t start = after + 1U;
    const std::size_t word_index = start / 64U;
    const unsigned offset = static_cast<unsigned>(start % 64U);
    const std::uint64_t candidate = words_[word_index] & ((~std::uint64_t{0}) << offset);
    if (candidate != 0U)
        return word_index * 64U + static_cast<std::size_t>(std::countr_zero(candidate));
    for (std::size_t i = word_index + 1U; i < words_.size(); ++i) {
        if (words_[i] != 0U)
            return i * 64U + static_cast<std::size_t>(std::countr_zero(words_[i]));
    }
    return std::nullopt;
}
}
