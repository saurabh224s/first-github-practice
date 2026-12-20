#pragma once

#include <string_view>

namespace globscout {

// Matches a byte-oriented wildcard pattern against a candidate string.
// '*' matches zero or more bytes, '?' matches exactly one byte.
// A backslash escapes the following byte. A trailing backslash is invalid.
[[nodiscard]] bool matches(std::string_view pattern, std::string_view candidate);

} // namespace globscout
