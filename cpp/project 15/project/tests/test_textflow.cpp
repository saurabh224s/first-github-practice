#include "textflow/textflow.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}
std::string run(const std::string& input, std::size_t width) {
    std::istringstream source(input);
    std::ostringstream result;
    textflow::wrap(source, result, width);
    return result.str();
}
int main() {
    require(run("one two three four", 7) == "one two\nthree\nfour\n", "wraps at width");
    require(run("  alpha   beta\n", 20) == "alpha beta\n", "normalizes whitespace");
    require(run("abcdefghij", 4) == "abcd\nefgh\nij\n", "splits overlong word");
    require(run("first\n\nsecond", 20) == "first\n\nsecond\n", "preserves paragraph break");
    require(run("\nfirst\n\nsecond\n", 20) == "\nfirst\n\nsecond\n\n", "preserves leading and trailing blank lines");
    require(run("", 10).empty(), "empty input");
    require(run("x", 1) == "x\n", "width one");
    bool rejected = false;
    try { (void)run("text", 0); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "rejects zero width");
    std::cout << "All TextFlow tests passed.\n";
}
