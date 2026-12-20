#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <string_view>

namespace linescout {

struct SearchOptions {
    bool ignore_case{false};
};

struct SearchResult {
    std::size_t matching_lines{0};
    std::size_t lines_read{0};
};

// Writes matching lines as "line-number:line-content".
// Returns false only when the input stream reports a read error.
bool search(std::istream& input, std::ostream& output,
            std::string_view query, SearchOptions options,
            SearchResult& result);

}  // namespace linescout
