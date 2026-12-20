#pragma once
#include <cstddef>
#include <string>
#include <string_view>
namespace jsonscope {
struct Result { bool valid{}; std::size_t error_offset{}; std::string message; };
Result validate(std::string_view input);
}
