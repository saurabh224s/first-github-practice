#include "linescout/search.hpp"

#include <istream>
#include <ostream>
#include <string>

namespace linescout {
namespace {

char lower_ascii(char value) {
    // Keep matching deterministic and explicitly ASCII-only on every locale.
    if (value >= 'A' && value <= 'Z') {
        return static_cast<char>(value - 'A' + 'a');
    }
    return value;
}

bool contains(std::string_view text, std::string_view query, bool ignore_case) {
    if (query.empty()) return true;
    if (query.size() > text.size()) return false;

    for (std::size_t start = 0; start <= text.size() - query.size(); ++start) {
        bool equal = true;
        for (std::size_t offset = 0; offset < query.size(); ++offset) {
            const char left = ignore_case ? lower_ascii(text[start + offset]) : text[start + offset];
            const char right = ignore_case ? lower_ascii(query[offset]) : query[offset];
            if (left != right) {
                equal = false;
                break;
            }
        }
        if (equal) return true;
    }
    return false;
}

}  // namespace

bool search(std::istream& input, std::ostream& output,
            std::string_view query, SearchOptions options,
            SearchResult& result) {
    result = {};
    std::string line;
    while (std::getline(input, line)) {
        ++result.lines_read;
        if (contains(line, query, options.ignore_case)) {
            output << result.lines_read << ':' << line << '\n';
            ++result.matching_lines;
        }
    }
    return input.eof() && !input.bad();
}

}  // namespace linescout
