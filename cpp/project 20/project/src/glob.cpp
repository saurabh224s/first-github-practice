#include "globscout/glob.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace globscout {

namespace {
enum class Kind { literal, one_byte, many_bytes };
struct Token {
    Kind kind;
    char value{};
};
}

bool matches(std::string_view pattern, std::string_view candidate) {
    std::vector<Token> tokens;
    tokens.reserve(pattern.size());
    for (std::size_t i = 0; i < pattern.size(); ++i) {
        const char byte = pattern[i];
        if (byte == '\\') {
            if (i + 1 == pattern.size()) {
                throw std::invalid_argument("pattern ends with an escape character");
            }
            tokens.push_back({Kind::literal, pattern[++i]});
        } else if (byte == '*') {
            if (tokens.empty() || tokens.back().kind != Kind::many_bytes) {
                tokens.push_back({Kind::many_bytes, 0});
            }
        } else if (byte == '?') {
            tokens.push_back({Kind::one_byte, 0});
        } else {
            tokens.push_back({Kind::literal, byte});
        }
    }

    // Rolling-row dynamic programming: O(P*N) time and O(N) auxiliary memory.
    std::vector<bool> previous(candidate.size() + 1, false);
    std::vector<bool> current(candidate.size() + 1, false);
    previous[0] = true;

    for (const Token token : tokens) {
        std::fill(current.begin(), current.end(), false);
        if (token.kind == Kind::many_bytes) {
            current[0] = previous[0];
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j] || current[j - 1];
            }
        } else if (token.kind == Kind::one_byte) {
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j - 1];
            }
        } else {
            for (std::size_t j = 1; j <= candidate.size(); ++j) {
                current[j] = previous[j - 1] && candidate[j - 1] == token.value;
            }
        }
        previous.swap(current);
    }
    return previous[candidate.size()];
}

} // namespace globscout
