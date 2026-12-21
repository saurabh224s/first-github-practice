#include "argcraft/parser.hpp"
#include <iostream>
#include <string>
#include <vector>
int main(int argc, char** argv) {
  std::vector<std::string> args;
  for (int i = 1; i < argc; ++i) args.emplace_back(argv[i]);
  const auto parsed = argcraft::parse_arguments(args);
  if (!parsed) { std::cerr << "error: " << parsed.error << '\n'; return 2; }
  for (int i = 0; i < parsed.options.times; ++i) {
    std::string message = "Hello, " + parsed.options.name + "!";
    if (parsed.options.loud) {
      for (char& ch : message) if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
    }
    std::cout << message << '\n';
  }
  return 0;
}
