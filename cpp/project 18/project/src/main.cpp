#include "csvpeek/csvpeek.hpp"
#include <fstream>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: csvpeek-cli <file|->\n";
        return 2;
    }
    std::ifstream file;
    std::istream* input = &std::cin;
    if (std::string(argv[1]) != "-") {
        file.open(argv[1], std::ios::binary);
        if (!file) {
            std::cerr << "csvpeek: cannot open input file\n";
            return 2;
        }
        input = &file;
    }
    const auto result = csvpeek::parse(*input);
    if (!result.ok) {
        std::cerr << "csvpeek: line " << result.error.line << ": "
                  << result.error.message << '\n';
        return 2;
    }
    for (const auto& row : result.rows) {
        std::cout << row.size();
        for (const auto& cell : row) std::cout << '\t' << cell;
        std::cout << '\n';
    }
    return 0;
}
