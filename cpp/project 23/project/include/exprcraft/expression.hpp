#pragma once
#include <string>
#include <string_view>
namespace exprcraft {
struct Result {
    bool ok;
    double value;
    std::string error;
};
[[nodiscard]] Result evaluate(std::string_view expression);
}
