#include "alignkit/align.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
namespace {
int failures = 0, checks = 0;
void check(bool condition, const char* message) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; ++failures; }
}
}
int main() {
    using namespace alignkit;
    check(align_down(13, 8) == 8U, "align down to eight");
    check(align_up(13, 8) == 16U, "align up to eight");
    check(align_down(16, 8) == 16U, "aligned value remains unchanged");
    check(align_up(16, 8) == 16U, "align-up exact boundary");
    check(align_up(0, 64) == 0U, "zero aligns to zero");
    check(is_aligned(128, 64), "aligned value detected");
    check(!is_aligned(130, 64), "unaligned value detected");
    check(!is_aligned(10, 0), "zero alignment rejected");
    check(!align_down(10, 3).has_value(), "non-power-of-two rejected");
    check(!align_up(10, 0).has_value(), "zero alignment rejected by align-up");
    check(align_up(1, std::uint64_t{1} << 63U) == (std::uint64_t{1} << 63U),
          "large power-of-two alignment");
    check(!align_up(std::numeric_limits<std::uint64_t>::max(), 2).has_value(),
          "align-up overflow rejected");
    check(align_down(std::numeric_limits<std::uint64_t>::max(), 8) ==
          (std::numeric_limits<std::uint64_t>::max() - 7U), "maximum value aligns down safely");
    if (failures) { std::cerr << failures << " of " << checks << " checks failed\n"; return 1; }
    std::cout << checks << " regression checks passed\n";
    return 0;
}
