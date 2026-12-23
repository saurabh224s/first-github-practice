#include "bitvector/bit_vector.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
int checks = 0;
void expect(bool condition, const std::string& name) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
}
}
int main() {
    using bitvector::BitVector;
    BitVector empty;
    expect(empty.size() == 0 && empty.count() == 0, "empty vector");
    expect(!empty.find_first(), "empty find first");
    BitVector bits(130);
    expect(bits.size() == 130, "size");
    expect(bits.count() == 0, "initial count");
    bits.set(0); bits.set(63); bits.set(64); bits.set(129);
    expect(bits.count() == 4, "count across words");
    expect(bits.test(63) && bits.test(64), "word boundary test");
    expect(bits.find_first() == 0U, "find first");
    expect(bits.find_next(0) == 63U, "find next within word");
    expect(bits.find_next(63) == 64U, "find next across words");
    expect(bits.find_next(64) == 129U, "find next final word");
    expect(!bits.find_next(129), "find next end");
    bits.flip(64);
    expect(!bits.test(64) && bits.count() == 3, "flip");
    bits.reset(63);
    expect(!bits.test(63) && bits.count() == 2, "reset");
    bits.set(63);
    expect(bits.count() == 3, "set restored");
    bool threw = false;
    try { bits.set(130); } catch (const std::out_of_range&) { threw = true; }
    expect(threw, "out of range set");
    threw = false;
    try { (void)bits.test(130); } catch (const std::out_of_range&) { threw = true; }
    expect(threw, "out of range test");
    BitVector full(64);
    full.set(63);
    expect(full.find_first() == 63U && full.count() == 1, "single high bit");
    std::cout << checks << " checks passed\n";
}
