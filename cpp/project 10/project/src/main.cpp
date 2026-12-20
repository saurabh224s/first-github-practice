#include "diffcraft.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
static std::vector<std::string> read_lines(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("cannot open file: " + path);
    std::vector<std::string> lines; std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    if (input.bad()) throw std::runtime_error("error while reading file: " + path);
    return lines;
}
int main(int argc, char** argv) {
    if (argc != 3) { std::cerr << "Usage: diffcraft <before-file> <after-file>\n"; return 2; }
    try {
        const auto before = read_lines(argv[1]), after = read_lines(argv[2]);
        const auto changes = diffcraft::compare(before, after);
        std::cout << "--- " << argv[1] << "\n+++ " << argv[2] << '\n';
        for (const auto& line : changes) std::cout << line << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "diffcraft: " << error.what() << '\n'; return 1;
    }
}
