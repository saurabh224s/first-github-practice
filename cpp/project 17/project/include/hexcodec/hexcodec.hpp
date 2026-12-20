#pragma once
#include <string>
#include <string_view>
namespace hexcodec {
std::string encode(std::string_view bytes);
std::string decode(std::string_view hex);
}
