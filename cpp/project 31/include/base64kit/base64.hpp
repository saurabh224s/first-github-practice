#pragma once
#include <string>
#include <string_view>
namespace base64kit {
std::string encode(std::string_view input);
bool decode(std::string_view input, std::string& output, std::string& error);
}
