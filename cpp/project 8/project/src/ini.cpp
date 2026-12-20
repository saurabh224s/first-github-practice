#include "inicraft/ini.hpp"
#include <algorithm>
#include <cctype>
namespace inicraft {
namespace {
std::string trim(std::string_view s) {
    auto first = std::find_if_not(s.begin(), s.end(), [](unsigned char c){ return std::isspace(c) != 0; });
    auto last = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char c){ return std::isspace(c) != 0; }).base();
    if (first >= last) return {};
    return std::string(first, last);
}
bool valid_name(const std::string& s) { return !s.empty() && s.find_first_of("[]=\\r\\n") == std::string::npos; }
}
std::optional<std::string> Document::get(std::string_view section, std::string_view key) const {
    auto sec = sections.find(std::string(section));
    if (sec == sections.end()) return std::nullopt;
    auto item = sec->second.find(std::string(key));
    if (item == sec->second.end()) return std::nullopt;
    return item->second;
}
Document parse(std::string_view input) {
    Document doc;
    std::string current;
    std::size_t line_no = 0, start = 0;
    while (start <= input.size()) {
        ++line_no;
        auto end = input.find('\\n', start);
        if (end == std::string_view::npos) end = input.size();
        auto line = trim(input.substr(start, end - start));
        if (!line.empty() && line.back() == '\\r') line.pop_back();
        if (!line.empty() && line.front() != ';' && line.front() != '#') {
            if (line.front() == '[') {
                if (line.size() < 3 || line.back() != ']') doc.diagnostics.push_back({line_no, "malformed section header"});
                else {
                    auto name = trim(std::string_view(line).substr(1, line.size()-2));
                    if (!valid_name(name)) doc.diagnostics.push_back({line_no, "invalid section name"});
                    else { current = name; doc.sections.try_emplace(current); }
                }
            } else {
                auto eq = line.find('=');
                if (eq == std::string::npos) doc.diagnostics.push_back({line_no, "expected key=value"});
                else {
                    auto key = trim(std::string_view(line).substr(0, eq));
                    auto value = trim(std::string_view(line).substr(eq+1));
                    if (!valid_name(key)) doc.diagnostics.push_back({line_no, "invalid or empty key"});
                    else {
                        auto& entries = doc.sections[current];
                        if (entries.contains(key)) doc.diagnostics.push_back({line_no, "duplicate key: " + key});
                        else entries.emplace(std::move(key), std::move(value));
                    }
                }
            }
        }
        if (end == input.size()) break;
        start = end + 1;
    }
    return doc;
}
}
