#include "argcraft/parser.hpp"
#include <iostream>
#include <string>
#include <vector>
#define CHECK(condition) do { if (!(condition)) { std::cerr << "CHECK failed at " << __FILE__ << ':' << __LINE__ << ": " #condition << '\n'; return 1; } } while (false)
int main() {
  using argcraft::parse_arguments;
  auto ok = parse_arguments({"--name", "Ada", "--times", "2", "--loud"});
  CHECK(ok && ok.options.name == "Ada" && ok.options.times == 2 && ok.options.loud);
  auto short_form = parse_arguments({"-n", "Lin", "-t", "1"});
  CHECK(short_form && short_form.options.name == "Lin");
  auto equals_form = parse_arguments({"--name=Grace", "--times=3"});
  CHECK(equals_form && equals_form.options.name == "Grace" && equals_form.options.times == 3);
  auto short_equals = parse_arguments({"-n=Katherine", "-t=4"});
  CHECK(short_equals && short_equals.options.name == "Katherine" && short_equals.options.times == 4);
  auto positional = parse_arguments({"--name", "Ada", "input.txt", "--", "-file"});
  CHECK(positional && positional.options.positional.size() == 2);
  auto missing = parse_arguments({"--name"});
  CHECK(!missing && missing.error == "missing value for --name");
  auto unknown = parse_arguments({"--name", "Ada", "--wat"});
  CHECK(!unknown && unknown.error == "unknown option: --wat");
  auto bad_count = parse_arguments({"--name", "Ada", "--times", "0"});
  CHECK(!bad_count);
  auto bad_suffix = parse_arguments({"--name", "Ada", "--times=2x"});
  CHECK(!bad_suffix);
  auto duplicate_name = parse_arguments({"--name", "Ada", "-n", "Grace"});
  CHECK(!duplicate_name && duplicate_name.error == "duplicate option: --name");
  auto duplicate_times = parse_arguments({"--name", "Ada", "--times", "1", "-t", "2"});
  CHECK(!duplicate_times && duplicate_times.error == "duplicate option: --times");
  auto duplicate_flag = parse_arguments({"--name", "Ada", "--loud", "-l"});
  CHECK(!duplicate_flag && duplicate_flag.error == "duplicate option: --loud");
  auto empty_name = parse_arguments({"--name="});
  CHECK(!empty_name && empty_name.error == "--name must not be empty");
  auto missing_times = parse_arguments({"--name", "Ada", "--times"});
  CHECK(!missing_times && missing_times.error == "missing value for --times");
  auto after_dash = parse_arguments({"--name", "Ada", "--", "--loud"});
  CHECK(after_dash && !after_dash.options.loud && after_dash.options.positional.size() == 1);
  std::cout << "All 15 parser scenarios passed\n";
  return 0;
}
