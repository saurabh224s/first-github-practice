#include "base64kit/base64.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
int main(int argc, char** argv) {
  if (argc != 3 || (std::string(argv[1]) != "encode" && std::string(argv[1]) != "decode")) {
    std::cerr << "usage: base64kit_cli encode|decode FILE|-\n"; return 2;
  }
  std::string input;
  if (std::string(argv[2]) == "-") input.assign(std::istreambuf_iterator<char>(std::cin), {});
  else { std::ifstream file(argv[2], std::ios::binary); if (!file) { std::cerr << "cannot open input file\n"; return 2; } input.assign(std::istreambuf_iterator<char>(file), {}); if (file.bad()) { std::cerr << "input read failed\n"; return 2; } }
  if (std::string(argv[1]) == "encode") std::cout << base64kit::encode(input);
  else { std::string decoded, error; if (!base64kit::decode(input, decoded, error)) { std::cerr << error << '\n'; return 2; } std::cout.write(decoded.data(), static_cast<std::streamsize>(decoded.size())); }
}
