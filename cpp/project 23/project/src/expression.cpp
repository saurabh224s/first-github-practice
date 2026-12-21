#include "exprcraft/expression.hpp"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <string>
namespace exprcraft {
namespace {
class Parser {
public:
    explicit Parser(std::string_view input) : input_(input) {}
    Result run() {
        try {
            const double value = expression();
            spaces();
            if (pos_ != input_.size()) fail("unexpected character");
            if (!std::isfinite(value)) fail("result is not finite");
            return {true, value, {}};
        } catch (const std::string& message) {
            return {false, 0.0, message};
        }
    }
private:
    std::string_view input_;
    std::size_t pos_ = 0;
    void spaces() { while (pos_ < input_.size() && std::isspace(static_cast<unsigned char>(input_[pos_]))) ++pos_; }
    [[noreturn]] void fail(const char* message) const { throw std::string(message) + " at position " + std::to_string(pos_); }
    bool take(char c) { spaces(); if (pos_ < input_.size() && input_[pos_] == c) { ++pos_; return true; } return false; }
    double expression() {
        double value = term();
        for (;;) {
            if (take('+')) value += term();
            else if (take('-')) value -= term();
            else return value;
            if (!std::isfinite(value)) fail("non-finite intermediate result");
        }
    }
    double term() {
        double value = unary();
        for (;;) {
            if (take('*')) value *= unary();
            else if (take('/')) {
                const double divisor = unary();
                if (divisor == 0.0) fail("division by zero");
                value /= divisor;
            } else return value;
            if (!std::isfinite(value)) fail("non-finite intermediate result");
        }
    }
    double unary() {
        if (take('+')) return unary();
        if (take('-')) return -unary();
        return primary();
    }
    double primary() {
        if (take('(')) {
            const double value = expression();
            if (!take(')')) fail("expected ')'");
            return value;
        }
        spaces();
        if (pos_ >= input_.size()) fail("expected a number or '('");
        const std::string remaining(input_.substr(pos_));
        char* end = nullptr;
        const double value = std::strtod(remaining.c_str(), &end);
        if (end == remaining.c_str()) fail("expected a number or '('");
        const auto consumed = static_cast<std::size_t>(end - remaining.c_str());
        pos_ += consumed;
        if (!std::isfinite(value)) fail("number is not finite");
        return value;
    }
};
}
Result evaluate(std::string_view expression) {
    if (expression.empty()) return {false, 0.0, "expression is empty"};
    return Parser(expression).run();
}
}
