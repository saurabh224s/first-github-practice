#include "linescout/search.hpp"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 3 || argc > 4) {
        std::cerr << "Usage: linescout <file|-> <query> [--ignore-case]\n";
        return 2;
    }

    const bool ignore_case = argc == 4 && std::string(argv[3]) == "--ignore-case";
    if (argc == 4 && !ignore_case) {
        std::cerr << "Unknown option: " << argv[3] << '\n';
        return 2;
    }

    const std::string path = argv[1];
    std::ifstream file;
    std::istream* input = &std::cin;
    if (path != "-") {
        file.open(path);
        if (!file) {
            std::cerr << "Error: cannot open input file: " << path << '\n';
            return 2;
        }
        input = &file;
    }

    linescout::SearchResult result;
    if (!linescout::search(*input, std::cout, argv[2],
                           {ignore_case}, result)) {
        std::cerr << "Error: failed while reading input\n";
        return 2;
    }
    return result.matching_lines == 0 ? 1 : 0;
}
