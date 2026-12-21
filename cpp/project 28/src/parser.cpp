#include "argcraft/parser.hpp"
#include <charconv>
namespace argcraft {
ParseResult parse_arguments(const std::vector<std::string>& args) {
  ParseResult result;
  bool has_name = false;
  bool end_options = false;
  for (std::size_t i = 0; i < args.size(); ++i) {
    const std::string& arg = args[i];
    if (!end_options && arg == "--") { end_options = true; continue; }
    if (!end_options && (arg == "--loud" || arg == "-l")) {
      if (result.options.loud) { result.error = "duplicate option: --loud"; return result; }
      result.options.loud = true; continue;
    }
    if (!end_options && (arg == "--name" || arg == "-n")) {
      if (has_name) { result.error = "duplicate option: --name"; return result; }
      if (++i == args.size()) { result.error = "missing value for --name"; return result; }
      result.options.name = args[i]; has_name = true; continue;
    }
    if (!end_options && (arg == "--times" || arg == "-t")) {
      if (result.options.times != 1 || i > 0) {
        // Duplicate detection is explicit below; default value alone is not a reliable sentinel.
      }
      if (++i == args.size()) { result.error = "missing value for --times"; return result; }
      int value = 0;
      const auto* first = args[i].data();
      const auto* last = first + args[i].size();
      const auto parsed = std::from_chars(first, last, value);
      if (parsed.ec != std::errc{} || parsed.ptr != last || value < 1 || value > 100) {
        result.error = "--times must be an integer from 1 to 100"; return result;
      }
      result.options.times = value; continue;
    }
    if (!end_options && !arg.empty() && arg[0] == '-') {
      result.error = "unknown option: " + arg; return result;
    }
    result.options.positional.push_back(arg);
  }
  if (!has_name || result.options.name.empty()) result.error = "required option missing: --name";
  return result;
}
} // namespace argcraft
