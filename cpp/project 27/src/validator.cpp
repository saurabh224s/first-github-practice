#include "validator.hpp"
#include <vector>
namespace delimcheck {
namespace {
struct Opener { char value; std::size_t offset; };
char closer_for(char c) { return c == '(' ? ')' : c == '[' ? ']' : '}'; }
bool is_opener(char c) { return c == '(' || c == '[' || c == '{'; }
bool is_closer(char c) { return c == ')' || c == ']' || c == '}'; }
}
Result validate(std::string_view input) {
  std::vector<Opener> stack;
  char quote = '\0';
  std::size_t quote_offset = 0;
  bool escaped = false;
  for (std::size_t i = 0; i < input.size(); ++i) {
    const char c = input[i];
    if (quote != '\0') {
      if (escaped) { escaped = false; continue; }
      if (c == '\\') { escaped = true; continue; }
      if (c == quote) quote = '\0';
      continue;
    }
    if (c == '/' && i + 1 < input.size() && input[i + 1] == '/') break;
    if (c == '\'' || c == '"') { quote = c; quote_offset = i; continue; }
    if (is_opener(c)) { stack.push_back({c, i}); continue; }
    if (is_closer(c)) {
      if (stack.empty()) return {false, Diagnostic{ErrorKind::unexpected_closer, c, '\0', i}};
      const char expected = closer_for(stack.back().value);
      if (c != expected) return {false, Diagnostic{ErrorKind::mismatched_closer, c, expected, i}};
      stack.pop_back();
    }
  }
  if (quote != '\0') return {false, Diagnostic{ErrorKind::unterminated_string, quote, '\0', quote_offset}};
  if (!stack.empty()) return {false, Diagnostic{ErrorKind::unclosed_opener, stack.back().value, closer_for(stack.back().value), stack.back().offset}};
  return {true, std::nullopt};
}
std::string describe(const Diagnostic& d) {
  switch (d.kind) {
    case ErrorKind::unexpected_closer: return "unexpected closing delimiter '" + std::string(1, d.found) + "'";
    case ErrorKind::mismatched_closer: return "mismatched delimiter: expected '" + std::string(1, d.expected) + "' but found '" + std::string(1, d.found) + "'";
    case ErrorKind::unclosed_opener: return "unclosed delimiter '" + std::string(1, d.found) + "' (expected '" + std::string(1, d.expected) + "')";
    case ErrorKind::unterminated_string: return "unterminated quoted string";
  }
  return "invalid input";
}
}
