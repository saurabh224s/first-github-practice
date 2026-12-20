#include "bytecount/count.hpp"
#include <fstream>
#include <iostream>
#include <string_view>
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: bytecount <file|->\\nUse '-' to read standard input.\\n"; return 2; }
    try {
        bytecount::Counts c;
        if (std::string_view(argv[1]) == "-") c = bytecount::count_stream(std::cin);
        else {
            std::ifstream file(argv[1], std::ios::binary);
            if (!file) { std::cerr << "bytecount: cannot open '" << argv[1] << "'\\n"; return 2; }
            c = bytecount::count_stream(file);
        }
        std::cout << "bytes: " << c.bytes << "\\nlines: " << c.lines << "\\nwords: " << c.words << '\\n';
        return 0;
    } catch (const std::exception& e) { std::cerr << "bytecount: " << e.what() << '\\n'; return 2; }
}
