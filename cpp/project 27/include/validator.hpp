#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
namespace delimcheck {
enum class ErrorKind { unexpected_closer, mismatched_closer, unclosed_opener, unterminated_string };
struct Diagnostic { ErrorKind kind; char found{}; char expected{}; std::size_t offset{}; };
struct Result { bool valid{}; std::optional<Diagnostic> diagnostic; };
// Checks (), [], and {} outside single/double quoted strings and // comments.
[[nodiscard]] Result validate(std::string_view input);
[[nodiscard]] std::string describe(const Diagnostic& diagnostic);
}
