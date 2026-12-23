#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace bitvector {
class BitVector {
public:
    explicit BitVector(std::size_t bit_count = 0);
    [[nodiscard]] std::size_t size() const noexcept;
    void set(std::size_t index);
    void reset(std::size_t index);
    void flip(std::size_t index);
    [[nodiscard]] bool test(std::size_t index) const;
    [[nodiscard]] std::size_t count() const noexcept;
    [[nodiscard]] std::optional<std::size_t> find_first() const noexcept;
    [[nodiscard]] std::optional<std::size_t> find_next(std::size_t after) const noexcept;
private:
    void check_index(std::size_t index) const;
    std::size_t bit_count_;
    std::vector<std::uint64_t> words_;
};
}
