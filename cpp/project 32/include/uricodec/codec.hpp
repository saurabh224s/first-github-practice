#pragma once
#include <string>
#include <string_view>

namespace uricodec {
std::string encode_component(std::string_view input);
bool decode_component(std::string_view input, std::string& output, std::string& error);
}
