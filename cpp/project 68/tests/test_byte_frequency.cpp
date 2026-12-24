#include "stats/byte_frequency.hpp"
#include <cstdint>
#include <iostream>
#include <vector>
namespace { int failures=0; int checks=0;
#define CHECK(x) do { ++checks; if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; ++failures; } } while(false)
}
int main() {
    using byte_frequency::count;
    {
        const auto h=count({0,1,1,2,2,2,255});
        CHECK(h[0]==1); CHECK(h[1]==2); CHECK(h[2]==3); CHECK(h[255]==1);
    }
    {
        const auto h=count({});
        std::size_t total=0; for (const auto n:h) total+=n;
        CHECK(total==0);
    }
    {
        const auto h=count({42,42,42});
        CHECK(h[42]==3);
    }
    {
        const std::vector<std::uint8_t> input{0,7,7,255};
        const auto copy=input; (void)count(input); CHECK(input==copy);
    }
    {
        std::vector<std::uint8_t> all(256);
        for (std::size_t i=0;i<all.size();++i) all[i]=static_cast<std::uint8_t>(i);
        const auto h=count(all);
        bool every_once=true; for (const auto n:h) every_once=every_once && n==1;
        CHECK(every_once);
    }
    if (failures) { std::cerr<<failures<<" of "<<checks<<" checks failed\n"; return 1; }
    std::cout<<checks<<" checks passed\n";
}
