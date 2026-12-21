# ExprCraft — Project Summary

ExprCraft is a dependency-free C++20 arithmetic-expression evaluator. It accepts decimal numbers, unary signs, parentheses, and the four basic operators (+, -, *, /), applying conventional precedence and left associativity. It reports malformed expressions and division by zero rather than silently producing a result.

## Features
- Reusable evaluation API returning either a numeric result or an error.
- Recursive-descent parser with expression, term, unary, and primary levels.
- Whitespace support and position-aware diagnostics.
- CLI accepts one quoted expression.
- CMake build and deterministic tests.

## Scope and limitations
This project intentionally excludes exponentiation, variables, functions, implicit multiplication, and locale-specific number formats. Numeric values use double precision; this is an educational calculator, not an exact-decimal financial engine.
