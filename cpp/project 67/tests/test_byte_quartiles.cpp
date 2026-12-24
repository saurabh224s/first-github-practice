#include "stats/byte_quartiles.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

namespace {
int failures = 0;
#define CHECK(condition) do { \
    if (!(condition)) { \
        std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n"; \
        ++failures; \
    } \
} while (false)
}

int main() {
    using byte_quartiles::summarize;
    {
        const auto r = summarize({1, 2, 3, 4, 5, 6, 7, 8});
        CHECK(r.has_value());
        CHECK(r->q1 == 2);
        CHECK(r->median == 4);
        CHECK(r->q3 == 6);
    }
    {
        const auto r = summarize({8, 1, 7, 3, 5});
        CHECK(r->q1 == 3);
        CHECK(r->median == 5);
        CHECK(r->q3 == 7);
    }
    CHECK(!summarize({}).has_value());
    {
        const auto r = summarize({42});
        CHECK(r->q1 == 42 && r->median == 42 && r->q3 == 42);
    }
    {
        const auto r = summarize({4, 4, 4, 4});
        CHECK(r->q1 == 4 && r->median == 4 && r->q3 == 4);
    }
    {
        const auto r = summarize({0, 255});
        CHECK(r->q1 == 0 && r->median == 0 && r->q3 == 255);
    }
    {
        const std::vector<std::uint8_t> input{9, 1, 7, 3};
        const auto copy = input;
        (void)summarize(input);
        CHECK(input == copy);
    }

    if (failures != 0) {
        std::cerr << failures << " checks failed\n";
        return 1;
    }
    std::cout << "13 checks passed\n";
    return 0;
}
