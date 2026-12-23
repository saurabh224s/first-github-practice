#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace bitsetops {
class BitSet {
public:
 explicit BitSet(std::size_t size);
 [[nodiscard]] std::size_t size() const noexcept;
 void set(std::size_t index);
 [[nodiscard]] bool test(std::size_t index) const;
 [[nodiscard]] BitSet unite(const BitSet& other) const;
 [[nodiscard]] BitSet intersect(const BitSet& other) const;
 [[nodiscard]] BitSet difference(const BitSet& other) const;
 [[nodiscard]] std::size_t count() const noexcept;
private:
 void require_compatible(const BitSet& other) const;
 std::size_t size_;
 std::vector<std::uint64_t> words_;
};
}
