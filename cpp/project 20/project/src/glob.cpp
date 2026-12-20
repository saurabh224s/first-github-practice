#include "globscout/glob.hpp"

#include <stdexcept>
#include <string>
#include <vector>

namespace globscout {

bool matches(std::string_view pattern, std::string_view candidate) {
    std::string tokens;
    tokens.reserve(pattern.size());
    for (std::size_t i = 0; i < pattern.size(); ++i) {
        if (pattern[i] == '\\') {
            if (i + 1 == pattern.size()) {
                throw std::invalid_argument("pattern ends with an escape character");
            }
            tokens.push_back('\x01');
            tokens.push_back(pattern[++i]);
        } else if (pattern[i] == '*') {
            if (tokens.empty() || tokens.back() != '*') {
                tokens.push_back('*');
            }
        } else {
            tokens.push_back(pattern[i]);
        }
    }

    // Dynamic programming with two rows: O(pattern_bytes * candidate_bytes) time,
    // O(candidate_bytes) auxiliary memory. Escaped bytes use a marker pair.
    std::vector<bool> previous(candidate.size() + 1, false);
    std::vector<bool> current(candidate.size() + 1, false);
    previous[0] = true;

    std::size_t i = 0;
    while (i < tokens.size()) {
        std::fill(current.begin(), current.end(), false);
        const char token = tokens[i];
        if (token == '\x01') {
            const char literal = tokens[i + 1];
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j - 1] && candidate[j - 1] == literal;
            }
            i += 2;
        } else if (token == '*') {
            current[0] = previous[0];
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j] || current[j - 1];
            }
            ++i;
        } else if (token == '?') {
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j - 1];
            }
            ++i;
        } else {
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j - 1] && candidate[j - 1] == token;
            }
            ++i;
        }
        previous.swap(current);
    }
    return previous[candidate.size()];
}

} // namespace globscout
