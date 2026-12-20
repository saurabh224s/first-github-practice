#include "textflow/textflow.hpp"
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <string>
namespace textflow {
namespace {
void append_word(std::string& line, std::ostream& output,
                 const std::string& word, std::size_t width) {
    std::size_t offset = 0;
    while (offset < word.size()) {
        if (!line.empty() && line.size() + 1 > width) {
            output << line << '\\n';
            line.clear();
        }
        const std::size_t room = width - line.size() - (line.empty() ? 0U : 1U);
        if (room == 0) {
            output << line << '\\n';
            line.clear();
            continue;
        }
        const std::size_t count = std::min(room, word.size() - offset);
        if (!line.empty()) line.push_back(' ');
        line.append(word, offset, count);
        offset += count;
        if (offset < word.size()) {
            output << line << '\\n';
            line.clear();
        }
    }
}
}
void wrap(std::istream& input, std::ostream& output, std::size_t width) {
    if (width == 0) throw std::invalid_argument("width must be greater than zero");
    std::string source_line;
    std::string line;
    bool paragraph_has_text = false;
    while (std::getline(input, source_line)) {
        std::istringstream words(source_line);
        std::string word;
        bool line_has_word = false;
        while (words >> word) {
            if (!line.empty() && line.size() + 1 + std::min(word.size(), width) > width) {
                output << line << '\\n';
                line.clear();
            }
            append_word(line, output, word, width);
            line_has_word = true;
            paragraph_has_text = true;
        }
        if (!line_has_word) {
            if (!line.empty()) {
                output << line << '\\n';
                line.clear();
            }
            if (paragraph_has_text) {
                output << '\\n';
                paragraph_has_text = false;
            } else if (!input.eof()) {
                output << '\\n';
            }
        }
    }
    if (!line.empty()) output << line << '\\n';
}
}
