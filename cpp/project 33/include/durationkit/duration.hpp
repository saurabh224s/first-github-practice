#pragma once
#include <chrono>
#include <string>
#include <string_view>
namespace durationkit {
bool parse_duration(std::string_view text, std::chrono::milliseconds& result, std::string& error);
std::string format_duration(std::chrono::milliseconds value);
}
