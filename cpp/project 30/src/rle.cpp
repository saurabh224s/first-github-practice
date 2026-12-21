#include "runpack/rle.hpp"
namespace runpack {
std::vector<std::uint8_t> encode(std::span<const std::uint8_t> input) {
    std::vector<std::uint8_t> result;
    result.reserve(input.size() * 2);
    std::size_t i = 0;
    while (i < input.size()) {
        std::size_t run = 1;
        while (i + run < input.size() && input[i + run] == input[i] && run < 255) ++run;
        result.push_back(static_cast<std::uint8_t>(run));
        result.push_back(input[i]);
        i += run;
    }
    return result;
}
bool decode(std::span<const std::uint8_t> encoded, std::vector<std::uint8_t>& output) {
    output.clear();
    if (encoded.size() % 2 != 0) return false;
    for (std::size_t i = 0; i < encoded.size(); i += 2) {
        const auto count = encoded[i];
        if (count == 0) { output.clear(); return false; }
        output.insert(output.end(), count, encoded[i + 1]);
    }
    return true;
}
}
