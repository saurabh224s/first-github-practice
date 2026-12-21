#pragma once

#include <string>
#include <string_view>

namespace pathweave {

struct NormalizeResult {
    bool ok{};
    std::string path;
    std::string error;
};

// Normalize a portable relative path. Both '/' and '\\' are separators.
// Absolute paths, drive-prefixed paths, NUL bytes, and attempts to walk
// above the logical root are rejected. An empty normalized path is ".".
[[nodiscard]] NormalizeResult normalize_relative_path(std::string_view input);

} // namespace pathweave
