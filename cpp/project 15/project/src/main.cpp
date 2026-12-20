#include "textflow/textflow.hpp"
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: textflow-cli <width> <file|->\\n";
        return 2;
    }
    try {
        std::size_t used = 0;
        const auto width = std::stoull(argv[1], &used);
        if (used != std::string(argv[1]).size() || width == 0 ||
            width > static_cast<unsigned long long>(std::numeric_limits<std::size_t>::max())) {
            std::cerr << "Width must be a positive integer.\\n";
            return 2;
        }
        if (std::string(argv[2]) == "-") {
            textflow::wrap(std::cin, std::cout, static_cast<std::size_t>(width));
        } else {
            std::ifstream input(argv[2]);
            if (!input) {
                std::cerr << "Cannot open input file: " << argv[2] << '\\n';
                return 2;
            }
            textflow::wrap(input, std::cout, static_cast<std::size_t>(width));
            if (input.bad()) {
                std::cerr << "Error while reading input file.\\n";
                return 2;
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "textflow: " << error.what() << '\\n';
        return 2;
    }
}
