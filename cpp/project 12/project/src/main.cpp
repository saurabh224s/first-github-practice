#include "wordweaver.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: wordweaver <file|->\n"; return 2; }
    try {
        if (std::string(argv[1]) == "-") {
            const auto counts = wordweaver::count_words(std::cin);
            for (const auto& [word, count] : counts) std::cout << word << '\t' << count << '\n';
        } else {
            std::ifstream file(argv[1], std::ios::binary);
            if (!file) throw std::runtime_error("cannot open input file");
            const auto counts = wordweaver::count_words(file);
            for (const auto& [word, count] : counts) std::cout << word << '\t' << count << '\n';
        }
    } catch (const std::exception& error) { std::cerr << "wordweaver: " << error.what() << '\n'; return 1; }
}
