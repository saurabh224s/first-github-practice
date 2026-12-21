#include "rangeforge/rangeforge.hpp"
#include <exception>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    try {
        std::string input;
        if (argc > 2) { std::cerr << "usage: rangeforge [ranges]\n"; return 2; }
        if (argc == 2) input = argv[1];
        else if (!std::getline(std::cin, input)) { std::cerr << "error: no input\n"; return 2; }
        const auto merged = rangeforge::normalize(rangeforge::parse(input));
        std::cout << rangeforge::format(merged) << '\n';
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 2;
    }
}
