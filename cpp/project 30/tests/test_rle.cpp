#include "runpack/rle.hpp"
#include <cstdint>
#include <iostream>
#include <vector>
#define CHECK(x) do { if (!(x)) { std::cerr << "CHECK failed: " #x << " at line " << __LINE__ << '\n'; return 1; } } while (false)
int main() {
    using Bytes = std::vector<std::uint8_t>;
    const Bytes empty;
    CHECK(runpack::encode(empty).empty());
    Bytes decoded{9};
    CHECK(runpack::decode({}, decoded) && decoded.empty());
    const Bytes plain{'a','a','a','b','c','c'};
    const Bytes packed{3,'a',1,'b',2,'c'};
    CHECK(runpack::encode(plain) == packed);
    CHECK(runpack::decode(packed, decoded) && decoded == plain);
    const Bytes binary{0,0,255,255,255,1};
    CHECK(runpack::decode(runpack::encode(binary), decoded) && decoded == binary);
    const Bytes long_run(256, 42);
    const Bytes expected{255,42,1,42};
    CHECK(runpack::encode(long_run) == expected);
    CHECK(runpack::decode(expected, decoded) && decoded == long_run);
    CHECK(!runpack::decode(Bytes{2}, decoded));
    CHECK(!runpack::decode(Bytes{0,7}, decoded));
    return 0;
}
