#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string_view>

// TempForge: convert a scalar temperature between C, F, and K.
int main(int argc, char** argv) {
  if (argc != 4) { std::cerr << "Usage: tempforge VALUE FROM TO (C|F|K)\n"; return 2; }
  double value{};
  const std::string_view text{argv[1]};
  const auto parsed = std::from_chars(text.data(), text.data() + text.size(), value);
  if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() || !std::isfinite(value)) {
    std::cerr << "Error: VALUE must be finite numeric input\n"; return 2;
  }
  auto kelvin = [&](char s) { return s == 'C' ? value + 273.15 : s == 'F' ? (value - 32.0) * 5.0 / 9.0 + 273.15 : value; };
  const char from = argv[2][0], to = argv[3][0];
  if (argv[2][1] != '\0' || argv[3][1] != '\0' || (from!='C'&&from!='F'&&from!='K') || (to!='C'&&to!='F'&&to!='K')) {
    std::cerr << "Error: scales must be C, F, or K\n"; return 2;
  }
  const double k = kelvin(from);
  if (!std::isfinite(k) || k < 0.0) { std::cerr << "Error: below absolute zero\n"; return 2; }
  const double result = to=='C' ? k-273.15 : to=='F' ? (k-273.15)*9.0/5.0+32.0 : k;
  std::cout << std::fixed << std::setprecision(2) << value << " " << from << " = " << result << " " << to << '\n';
}
