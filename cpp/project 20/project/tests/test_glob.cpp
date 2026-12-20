#include "globscout/glob.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
int failures = 0;
void check(bool condition, std::string_view name) {
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}
}

int main() {
    check(globscout::matches("", ""), "empty pattern matches empty candidate");
    check(!globscout::matches("", "x"), "empty pattern rejects non-empty candidate");
    check(globscout::matches("*", ""), "star matches empty candidate");
    check(globscout::matches("a?c", "abc"), "question mark matches one byte");
    check(!globscout::matches("a?c", "ac"), "question mark requires one byte");
    check(globscout::matches("a*c", "abbbc"), "star matches many bytes");
    check(globscout::matches("a*c", "ac"), "star matches zero bytes");
    check(globscout::matches("**a***", "ba"), "repeated stars are normalized");
    check(globscout::matches(R"(file\?.txt)", "file?.txt"), "escaped question mark is literal");
    check(globscout::matches(R"(a\*b)", "a*b"), "escaped star is literal");
    check(!globscout::matches(R"(a\*b)", "axxb"), "escaped star does not act as wildcard");

    const std::string control_byte(1, '\x01');
    check(globscout::matches(control_byte, control_byte), "control bytes remain valid literals");

    bool rejected = false;
    try {
        (void)globscout::matches("trailing\\", "trailing");
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    check(rejected, "trailing escape is rejected");

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "All GlobScout tests passed\n";
    return 0;
}
