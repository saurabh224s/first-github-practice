#include "pathweave/path.hpp"

#include <cctype>
#include <string>
#include <vector>

namespace pathweave {
namespace {
bool is_separator(char ch) noexcept { return ch == '/' || ch == '\\'; }
}

NormalizeResult normalize_relative_path(std::string_view input) {
    if (input.find('\\0') != std::string_view::npos) {
        return {false, {}, "path contains a NUL byte"};
    }
    if (!input.empty() && is_separator(input.front())) {
        return {false, {}, "absolute paths are not allowed"};
    }
    if (input.size() >= 2 &&
        std::isalpha(static_cast<unsigned char>(input[0])) != 0 && input[1] == ':') {
        return {false, {}, "drive-prefixed paths are not allowed"};
    }

    std::vector<std::string> components;
    std::size_t begin = 0;
    while (begin < input.size()) {
        while (begin < input.size() && is_separator(input[begin])) ++begin;
        if (begin == input.size()) break;
        std::size_t end = begin;
        while (end < input.size() && !is_separator(input[end])) ++end;
        const std::string_view part = input.substr(begin, end - begin);
        if (part == ".") {
            // Current-directory components do not affect the result.
        } else if (part == "..") {
            if (components.empty()) {
                return {false, {}, "path escapes the logical root"};
            }
            components.pop_back();
        } else {
            components.emplace_back(part);
        }
        begin = end;
    }

    std::string normalized;
    for (const auto& component : components) {
        if (!normalized.empty()) normalized.push_back('/');
        normalized += component;
    }
    if (normalized.empty()) normalized = ".";
    return {true, std::move(normalized), {}};
}

} // namespace pathweave
