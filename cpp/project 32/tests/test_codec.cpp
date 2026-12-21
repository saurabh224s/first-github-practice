#include "uricodec/codec.hpp"
#include <iostream>
#include <string>

int main() {
    int failures = 0;
    auto check = [&](bool ok, const char* name) {
        if (!ok) { std::cerr << "FAIL: " << name << '\n'; ++failures; }
    };
    check(uricodec::encode_component("hello world") == "hello%20world", "space encoding");
    check(uricodec::encode_component("a/b?x=1&y=2") == "a%2Fb%3Fx%3D1%26y%3D2", "reserved bytes encoded");
    check(uricodec::encode_component("AZaz09-._~") == "AZaz09-._~", "unreserved preserved");
    check(uricodec::encode_component(std::string("\0\xFF", 2)) == "%00%FF", "binary encoding");
    std::string out, error;
    check(uricodec::decode_component("hello%20world", out, error) && out == "hello world", "decode space");
    check(uricodec::decode_component("%00%ff", out, error) && out == std::string("\0\xFF", 2), "binary decoding");
    check(uricodec::decode_component("a+b", out, error) && out == "a+b", "plus remains literal");
    check(!uricodec::decode_component("%", out, error), "incomplete escape rejected");
    check(!uricodec::decode_component("%A", out, error), "short escape rejected");
    check(!uricodec::decode_component("%G0", out, error), "bad hex rejected");
    check(!uricodec::decode_component("%0g", out, error), "bad lowercase hex rejected");
    out = "keep-this-value";
    check(!uricodec::decode_component("prefix%Q0", out, error) && out == "keep-this-value", "failed decode leaves output unchanged");
    check(!error.empty(), "failed decode reports an error");
    check(uricodec::decode_component("plain", out, error) && out == "plain", "plain text round trip");
    if (failures) return 1;
    std::cout << "14 checks passed\n";
    return 0;
}
