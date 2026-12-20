#include "radixkit/radixkit.hpp"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
void require(bool condition, const char* message) {
    if (!condition) { std::cerr << "FAILED: " << message << '\n'; std::exit(1); }
}
int main() {
    require(radixkit::format(0, 2) == "0", "zero");
    require(radixkit::format(255, 16) == "ff", "hexadecimal");
    require(radixkit::format(10, 2) == "1010", "binary");
    require(radixkit::format(-42, 10) == "-42", "negative decimal");
    require(radixkit::format(35, 36) == "z", "base 36");
    require(radixkit::format(std::numeric_limits<std::int64_t>::max(), 10) == "9223372036854775807", "maximum signed value");
    require(radixkit::format(std::numeric_limits<std::int64_t>::min(), 10) == "-9223372036854775808", "minimum signed value");
    bool rejected = false;
    try { (void)radixkit::format(5, 1); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "rejects base below range");
    rejected = false;
    try { (void)radixkit::format(5, 37); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "rejects base above range");
    std::cout << "All RadixKit tests passed.\n";
}
