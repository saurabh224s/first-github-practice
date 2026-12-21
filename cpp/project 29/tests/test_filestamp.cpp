#include "filestamp.hpp"
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
namespace {
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
}
int main() {
    try {
        std::istringstream empty("");
        const auto e = filestamp::fingerprint(empty);
        check(e.bytes == 0, "empty stream byte count");
        check(e.hash == 14695981039346656037ULL, "empty stream offset basis");
        std::istringstream hello("hello");
        const auto h = filestamp::fingerprint(hello);
        check(h.bytes == 5, "hello byte count");
        check(filestamp::to_hex(h.hash) == "a430d84680aabd0b", "known FNV-1a vector");
        std::string binary("a\0b", 3);
        std::istringstream bytes(binary);
        const auto b = filestamp::fingerprint(bytes);
        check(b.bytes == 3, "binary stream byte count");
        check(b.hash != h.hash, "binary data affects hash");
        std::istringstream repeated("hello");
        check(filestamp::fingerprint(repeated).hash == h.hash, "deterministic result");
        check(filestamp::to_hex(0) == "0000000000000000", "zero hex formatting");
        check(filestamp::to_hex(std::numeric_limits<std::uint64_t>::max()) == "ffffffffffffffff", "maximum hex formatting");
        std::cout << "All FileStamp tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }
}
