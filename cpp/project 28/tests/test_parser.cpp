#include "argcraft/parser.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
  using argcraft::parse_arguments;
  auto ok = parse_arguments({"--name", "Ada", "--times", "2", "--loud"});
  assert(ok && ok.options.name == "Ada" && ok.options.times == 2 && ok.options.loud);
  auto short_form = parse_arguments({"-n", "Lin", "-t", "1"});
  assert(short_form && short_form.options.name == "Lin");
  auto positional = parse_arguments({"--name=ignored"});
  assert(!positional);
  auto missing = parse_arguments({"--name"});
  assert(!missing && missing.error == "missing value for --name");
  auto unknown = parse_arguments({"--name", "Ada", "--wat"});
  assert(!unknown && unknown.error == "unknown option: --wat");
  auto bad_count = parse_arguments({"--name", "Ada", "--times", "0"});
  assert(!bad_count);
  auto trailing = parse_arguments({"--name", "Ada", "--", "-file"});
  assert(trailing && trailing.options.positional.size() == 1);
  return 0;
}
