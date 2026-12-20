#pragma once
#include <cstdint>
#include <string>
namespace radixkit {
// Format a signed 64-bit integer in base 2..36 using lowercase digits.
std::string format(std::int64_t value, unsigned base);
}
