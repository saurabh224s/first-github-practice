#pragma once
#include <string>
#include <string_view>
#include <vector>
namespace argcraft {
struct Options {
  std::string name;
  int times{1};
  bool loud{false};
  std::vector<std::string> positional;
};
struct ParseResult {
  Options options;
  std::string error;
  explicit operator bool() const noexcept { return error.empty(); }
};
ParseResult parse_arguments(const std::vector<std::string>& args);
} // namespace argcraft
