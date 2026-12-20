#include "hexcodec/hexcodec.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
void require(bool condition, const char* message) {
    if (!condition) { std::cerr << "FAILED: " << message << '\n'; std::exit(1); }
}
int main() {
    require(hexcodec::encode("") == "", "encodes empty input");
    require(hexcodec::encode("Hello") == "48656c6c6f", "encodes ASCII");
    require(hexcodec::decode("48656c6c6f") == "Hello", "decodes ASCII");
    require(hexcodec::decode("4A6F") == "Jo", "accepts uppercase digits");
    const std::string binary{"A\0\xff", 3};
    require(hexcodec::decode(hexcodec::encode(binary)) == binary, "round trips binary bytes");
    bool rejected = false;
    try { (void)hexcodec::decode("abc"); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "rejects odd length");
    rejected = false;
    try { (void)hexcodec::decode("0g"); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "rejects non-hex digit");
    std::cout << "All HexCodec tests passed.\n";
}
