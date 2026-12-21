#include "validator.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
int main(int argc, char** argv) {
  std::string input;
  if (argc > 2) { std::cerr << "usage: delimcheck [file] (or provide text on stdin)\n"; return 2; }
  if (argc == 2) {
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) { std::cerr << "cannot open file: " << argv[1] << '\n'; return 2; }
    input.assign(std::istreambuf_iterator<char>(file), {});
    if (file.bad()) { std::cerr << "error reading file\n"; return 2; }
  } else input.assign(std::istreambuf_iterator<char>(std::cin), {});
  const auto result = delimcheck::validate(input);
  if (result.valid) { std::cout << "valid\n"; return 0; }
  std::cerr << "invalid at byte " << result.diagnostic->offset << ": " << delimcheck::describe(*result.diagnostic) << '\n';
  return 1;
}
