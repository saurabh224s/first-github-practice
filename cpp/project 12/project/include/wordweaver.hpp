#pragma once
#include <cstddef>
#include <istream>
#include <map>
#include <string>
namespace wordweaver {
using Frequencies = std::map<std::string, std::size_t>;
Frequencies count_words(std::istream& input);
}
