#include "exprcraft/expression.hpp"
#include <iomanip>
#include <iostream>
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: exprcraft-cli \"EXPRESSION\"\n";
        return 2;
    }
    const auto result = exprcraft::evaluate(argv[1]);
    if (!result.ok) {
        std::cerr << "Error: " << result.error << '\n';
        return 2;
    }
    std::cout << std::setprecision(15) << result.value << '\n';
    return 0;
}
