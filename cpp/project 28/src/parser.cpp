#include "argcraft/parser.hpp"
#include <charconv>
#include <system_error>
namespace argcraft {
ParseResult parse_arguments(const std::vector<std::string>& args) {
  ParseResult result;
  bool name_seen = false;
  bool times_seen = false;
  bool loud_seen = false;
  bool positional_only = false;

  const auto set_name = [&](const std::string& value) -> bool {
    if (name_seen) { result.error = "duplicate option: --name"; return false; }
    if (value.empty()) { result.error = "--name must not be empty"; return false; }
    result.options.name = value;
    name_seen = true;
    return true;
  };
  const auto set_times = [&](const std::string& value) -> bool {
    if (times_seen) { result.error = "duplicate option: --times"; return false; }
    int parsed_value = 0;
    const char* first = value.data();
    const char* last = first + value.size();
    const auto parsed = std::from_chars(first, last, parsed_value);
    if (parsed.ec != std::errc{} || parsed.ptr != last || parsed_value < 1 || parsed_value > 100) {
      result.error = "--times must be an integer from 1 to 100";
      return false;
    }
    result.options.times = parsed_value;
    times_seen = true;
    return true;
  };

  for (std::size_t i = 0; i < args.size(); ++i) {
    const std::string& arg = args[i];
    if (!positional_only && arg == "--") { positional_only = true; continue; }
    if (positional_only || arg.empty() || arg[0] != '-') {
      result.options.positional.push_back(arg);
      continue;
    }
    if (arg == "--loud" || arg == "-l") {
      if (loud_seen) { result.error = "duplicate option: --loud"; return result; }
      result.options.loud = true;
      loud_seen = true;
      continue;
    }

    const auto equals = arg.find('=');
    const std::string option = arg.substr(0, equals);
    const bool has_inline_value = equals != std::string::npos;
    if (option == "--name" || option == "-n") {
      std::string value;
      if (has_inline_value) value = arg.substr(equals + 1);
      else {
        if (i + 1 >= args.size()) { result.error = "missing value for --name"; return result; }
        value = args[++i];
      }
      if (!set_name(value)) return result;
      continue;
    }
    if (option == "--times" || option == "-t") {
      std::string value;
      if (has_inline_value) value = arg.substr(equals + 1);
      else {
        if (i + 1 >= args.size()) { result.error = "missing value for --times"; return result; }
        value = args[++i];
      }
      if (!set_times(value)) return result;
      continue;
    }
    result.error = "unknown option: " + option;
    return result;
  }
  if (!name_seen) result.error = "required option missing: --name";
  return result;
}
} // namespace argcraft
