#include "textflow/textflow.hpp"
#include <exception>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: textflow-cli <width 1..100000> <file|->\n";
        return 2;
    }
    try {
        if (argv[1][0] == '-') {
            std::cerr << "Width must be a positive integer.\n";
            return 2;
        }
        std::size_t used = 0;
        const auto parsed = std::stoull(argv[1], &used);
        if (used != std::string(argv[1]).size() || parsed == 0 || parsed > 100000) {
            std::cerr << "Width must be an integer from 1 to 100000.\n";
            return 2;
        }
        const auto width = static_cast<std::size_t>(parsed);
        if (std::string(argv[2]) == "-") {
            textflow::wrap(std::cin, std::cout, width);
        } else {
            std::ifstream input(argv[2]);
            if (!input) {
                std::cerr << "Cannot open input file: " << argv[2] << '\n';
                return 2;
            }
            textflow::wrap(input, std::cout, width);
            if (input.bad()) {
                std::cerr << "Error while reading input file.\n";
                return 2;
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "textflow: " << error.what() << '\n';
        return 2;
    }
}
