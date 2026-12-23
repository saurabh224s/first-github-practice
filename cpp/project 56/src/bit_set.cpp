#include "bitsetops/bit_set.hpp"
#include <bit>
#include <stdexcept>
namespace bitsetops {
BitSet::BitSet(std::size_t size): size_(size), words_(size/64U+(size%64U!=0U),0U) {}
std::size_t BitSet::size() const noexcept { return size_; }
void BitSet::set(std::size_t i) {
 if(i>=size_) throw std::out_of_range("bit index out of range");
 words_[i/64U] |= std::uint64_t{1} << (i%64U);
}
bool BitSet::test(std::size_t i) const {
 if(i>=size_) throw std::out_of_range("bit index out of range");
 return (words_[i/64U] & (std::uint64_t{1} << (i%64U))) != 0U;
}
void BitSet::require_compatible(const BitSet& other) const {
 if(size_!=other.size_) throw std::invalid_argument("bit-set sizes differ");
}
BitSet BitSet::unite(const BitSet& other) const {
 require_compatible(other); BitSet out(size_);
 for(std::size_t i=0;i<words_.size();++i) out.words_[i]=words_[i]|other.words_[i];
 return out;
}
BitSet BitSet::intersect(const BitSet& other) const {
 require_compatible(other); BitSet out(size_);
 for(std::size_t i=0;i<words_.size();++i) out.words_[i]=words_[i]&other.words_[i];
 return out;
}
BitSet BitSet::difference(const BitSet& other) const {
 require_compatible(other); BitSet out(size_);
 for(std::size_t i=0;i<words_.size();++i) out.words_[i]=words_[i]&~other.words_[i];
 return out;
}
std::size_t BitSet::count() const noexcept {
 std::size_t n=0; for(auto w:words_) n+=static_cast<std::size_t>(std::popcount(w)); return n;
}
}
