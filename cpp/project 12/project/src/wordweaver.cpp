#include "wordweaver.hpp"
#include <cctype>
#include <stdexcept>
namespace wordweaver {
Frequencies count_words(std::istream& input) {
    Frequencies counts;
    std::string token;
    char ch{};
    while (input.get(ch)) {
        const auto byte = static_cast<unsigned char>(ch);
        if (std::isalnum(byte)) token.push_back(static_cast<char>(std::tolower(byte)));
        else if (ch == '\'' && !token.empty()) token.push_back(ch);
        else if (!token.empty()) {
            if (token.back() == '\'') token.pop_back();
            if (!token.empty()) ++counts[token];
            token.clear();
        }
    }
    if (input.bad()) throw std::runtime_error("input read failure");
    if (!token.empty()) {
        if (token.back() == '\'') token.pop_back();
        if (!token.empty()) ++counts[token];
    }
    return counts;
}
}
