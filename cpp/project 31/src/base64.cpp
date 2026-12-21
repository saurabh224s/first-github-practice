#include "base64kit/base64.hpp"
#include <array>
namespace base64kit {
namespace {
constexpr std::string_view alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
constexpr std::array<signed char, 256> make_table() {
  std::array<signed char, 256> t{}; for (auto& x : t) x = -1;
  for (std::size_t i = 0; i < alphabet.size(); ++i) t[static_cast<unsigned char>(alphabet[i])] = static_cast<signed char>(i);
  return t;
}
constexpr auto table = make_table();
}
std::string encode(std::string_view input) {
  std::string out; out.reserve(((input.size() + 2) / 3) * 4);
  for (std::size_t i = 0; i < input.size(); i += 3) {
    const auto a = static_cast<unsigned char>(input[i]);
    const bool has_b = i + 1 < input.size(), has_c = i + 2 < input.size();
    const auto b = has_b ? static_cast<unsigned char>(input[i + 1]) : 0;
    const auto c = has_c ? static_cast<unsigned char>(input[i + 2]) : 0;
    out.push_back(alphabet[a >> 2]); out.push_back(alphabet[((a & 3U) << 4) | (b >> 4)]);
    out.push_back(has_b ? alphabet[((b & 15U) << 2) | (c >> 6)] : '=');
    out.push_back(has_c ? alphabet[c & 63U] : '=');
  }
  return out;
}
bool decode(std::string_view input, std::string& output, std::string& error) {
  output.clear(); error.clear();
  if (input.size() % 4 != 0) { error = "encoded length must be a multiple of four"; return false; }
  output.reserve((input.size() / 4) * 3);
  for (std::size_t i = 0; i < input.size(); i += 4) {
    const bool last = i + 4 == input.size();
    const char c0=input[i], c1=input[i+1], c2=input[i+2], c3=input[i+3];
    const auto v0=table[static_cast<unsigned char>(c0)], v1=table[static_cast<unsigned char>(c1)];
    if (v0 < 0 || v1 < 0) { error = "invalid Base64 character"; output.clear(); return false; }
    const bool p2=c2=='=', p3=c3=='=';
    if (p2 && (!p3 || !last || (v1 & 15) != 0)) { error="invalid padding"; output.clear(); return false; }
    if (p3 && !p2 && (!last || (table[static_cast<unsigned char>(c2)] < 0) || (table[static_cast<unsigned char>(c2)] & 3) != 0)) { error="invalid padding"; output.clear(); return false; }
    if (!p2 && table[static_cast<unsigned char>(c2)] < 0) { error="invalid Base64 character"; output.clear(); return false; }
    if (!p3 && table[static_cast<unsigned char>(c3)] < 0) { error="invalid Base64 character"; output.clear(); return false; }
    const int v2=p2?0:table[static_cast<unsigned char>(c2)], v3=p3?0:table[static_cast<unsigned char>(c3)];
    const unsigned int n=(static_cast<unsigned int>(v0)<<18)|(static_cast<unsigned int>(v1)<<12)|(static_cast<unsigned int>(v2)<<6)|static_cast<unsigned int>(v3);
    output.push_back(static_cast<char>((n>>16)&255U)); if (!p2) output.push_back(static_cast<char>((n>>8)&255U)); if (!p3) output.push_back(static_cast<char>(n&255U));
  }
  return true;
}
}
