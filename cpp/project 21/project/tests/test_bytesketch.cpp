#include "bytesketch/bytesketch.hpp"
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
namespace {
int failures = 0;
void check(bool condition, const std::string& message) {
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; ++failures; }
}
}
int main() {
    {
        std::istringstream input("Hello world\n");
        const auto s = bytesketch::analyze(input);
        check(s.total_bytes == 12U, "counts every byte");
        check(s.printable_ascii == 11U, "counts printable ASCII");
        check(s.whitespace_ascii == 2U, "counts ASCII whitespace");
        check(s.frequencies[static_cast<unsigned char>('l')] == 3U, "histogram");
        check(s.zero_bytes == 0U, "no null bytes");
        check(s.entropy_bits_per_byte > 0.0, "positive entropy");
    }
    {
        const std::string binary{"A\0B\0", 4};
        std::istringstream input(binary);
        const auto s = bytesketch::analyze(input);
        check(s.total_bytes == 4U, "binary byte count");
        check(s.zero_bytes == 2U, "embedded null bytes");
        check(s.printable_ascii == 2U, "binary printable count");
    }
    {
        std::istringstream input;
        const auto s = bytesketch::analyze(input);
        check(s.total_bytes == 0U, "empty input");
        check(s.entropy_bits_per_byte == 0.0, "empty entropy");
    }
    {
        std::istringstream input("aaaa");
        const auto s = bytesketch::analyze(input);
        check(std::abs(s.entropy_bits_per_byte) < 1e-12, "constant entropy");
    }
    return failures == 0 ? 0 : 1;
}
