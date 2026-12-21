#include "rangeforge/rangeforge.hpp"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
void check(bool condition, const char* message) {
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
template<class F> void rejects(F&& f, const char* message) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    check(false, message);
}
int main() {
    using namespace rangeforge;
    check(format(normalize(parse("1-3, 2, 5, 7-9, 8"))) == "1-3, 5, 7-9", "sort, overlap and merge");
    check(format(normalize(parse("4,3,2,1"))) == "1-4", "merge adjacency");
    check(format(normalize(parse("8"))) == "8", "single value");
    check(format(normalize(parse("0-0, 2-2"))) == "0, 2", "zero endpoints");
    check(format(normalize(parse("18446744073709551615"))) == "18446744073709551615", "uint64 max");
    check(format(normalize(parse("18446744073709551614-18446744073709551615"))) ==
          "18446744073709551614-18446744073709551615", "max boundary adjacency safe");
    rejects([] { (void)parse(""); }, "empty input rejected");
    rejects([] { (void)parse("1,,2"); }, "empty item rejected");
    rejects([] { (void)parse("5-2"); }, "reversed range rejected");
    rejects([] { (void)parse("1-2-3"); }, "multiple separators rejected");
    rejects([] { (void)parse("18446744073709551616"); }, "overflow rejected");
    rejects([] { (void)parse("1x"); }, "trailing junk rejected");
    rejects([] { (void)parse("-2"); }, "negative endpoint rejected");
    std::cout << "All RangeForge tests passed\n";
}
