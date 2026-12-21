#include "exprcraft/expression.hpp"
#include <cmath>
#include <iostream>
int main() {
    int failures = 0;
    const auto check = [&failures](const char* name, const std::string& input, double expected) {
        const auto result = exprcraft::evaluate(input);
        if (!result.ok || std::abs(result.value - expected) > 1e-10) {
            std::cerr << "FAIL: " << name << '\n'; ++failures;
        }
    };
    const auto rejects = [&failures](const char* name, const std::string& input) {
        if (exprcraft::evaluate(input).ok) { std::cerr << "FAIL: " << name << '\n'; ++failures; }
    };
    check("precedence", "2 + 3 * 4", 14);
    check("parentheses", "(2 + 3) * 4", 20);
    check("unary", "-(3 + 2) * -2", 10);
    check("decimals", "1.5 + 2.25", 3.75);
    check("spaces", " 8 / 2 - 1 ", 3);
    rejects("division by zero", "4 / (2 - 2)");
    rejects("missing close", "(1 + 2");
    rejects("unexpected token", "2 + abc");
    rejects("empty", "");
    rejects("overflow", "1e308 * 1e308");
    if (failures == 0) std::cout << "All ExprCraft tests passed\n";
    return failures == 0 ? 0 : 1;
}
