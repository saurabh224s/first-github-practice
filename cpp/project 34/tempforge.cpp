#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string_view>

// TempForge: convert a scalar temperature between C, F, and K.
int main(int argc, char** argv) {
  if (argc != 4) {
    std::cerr << "Usage: tempforge VALUE FROM TO (C|F|K)\\n";
    return 2;
  }

  double value{};
  const std::string_view text{argv[1]};
  const auto parsed = std::from_chars(text.data(), text.data() + text.size(), value);
  if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() ||
      !std::isfinite(value)) {
    std::cerr << "Error: VALUE must be finite numeric input\\n";
    return 2;
  }

  const std::string_view from_text{argv[2]};
  const std::string_view to_text{argv[3]};
  if (from_text.size() != 1 || to_text.size() != 1) {
    std::cerr << "Error: scales must be C, F, or K\\n";
    return 2;
  }
  const char from = from_text.front();
  const char to = to_text.front();
  const auto valid_scale = [](char scale) {
    return scale == 'C' || scale == 'F' || scale == 'K';
  };
  if (!valid_scale(from) || !valid_scale(to)) {
    std::cerr << "Error: scales must be C, F, or K\\n";
    return 2;
  }

  const double kelvin = from == 'C' ? value + 273.15
                        : from == 'F' ? (value - 32.0) * 5.0 / 9.0 + 273.15
                                      : value;
  if (!std::isfinite(kelvin) || kelvin < 0.0) {
    std::cerr << "Error: below absolute zero\\n";
    return 2;
  }

  const double result = to == 'C' ? kelvin - 273.15
                         : to == 'F' ? (kelvin - 273.15) * 9.0 / 5.0 + 32.0
                                     : kelvin;
  std::cout << std::fixed << std::setprecision(2) << value << " " << from
            << " = " << result << " " << to << '\\n';
}
