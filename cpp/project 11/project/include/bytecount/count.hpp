#pragma once
#include <cstdint>
#include <istream>
#include <stdexcept>
namespace bytecount {
struct Counts { std::uint64_t bytes{}, lines{}, words{}; };
inline Counts count_stream(std::istream& in) {
    Counts c; bool in_word = false; char ch;
    while (in.get(ch)) {
        ++c.bytes;
        const auto u = static_cast<unsigned char>(ch);
        if (ch == '\n') ++c.lines;
        const bool ws = u == ' ' || u == '\t' || u == '\n' || u == '\r' || u == '\f' || u == '\v';
        if (ws) in_word = false;
        else if (!in_word) { ++c.words; in_word = true; }
    }
    if (in.bad()) throw std::runtime_error("I/O error while reading input");
    return c;
}
}
