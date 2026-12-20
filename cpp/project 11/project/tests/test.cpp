#include "bytecount/count.hpp"
#include <iostream>
#include <sstream>
#include <string>
int main() {
    int failures = 0;
    const auto check = [&failures](const char* name, std::string input, bytecount::Counts expected) {
        std::istringstream stream(std::move(input));
        const auto got = bytecount::count_stream(stream);
        if (got.bytes != expected.bytes || got.lines != expected.lines || got.words != expected.words) {
            std::cerr << "FAIL " << name << " (bytes=" << got.bytes << ", lines=" << got.lines << ", words=" << got.words << ")\\n";
            ++failures;
        } else std::cout << "PASS " << name << '\\n';
    };
    check("empty", "", {0,0,0});
    check("ordinary text", "one two\\nthree\\n", {14,2,3});
    check("all ASCII whitespace separators", "a\\tb\\rc\\fd\\ve", {9,0,5});
    check("final newline", "a\\n", {2,1,1});
    check("UTF-8 counted as bytes, not code points", "\\xC3\\xA9", {2,0,1});
    return failures == 0 ? 0 : 1;
}
