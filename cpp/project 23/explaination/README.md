# ExprCraft — Beginner-to-Advanced Explanation

## Beginner: expressions
An expression combines numbers and operators. Multiplication has higher precedence than addition, so 2 + 3 * 4 equals 14, not 20. Parentheses explicitly group operations.

## Intermediate: recursive descent
A recursive-descent parser is a set of functions that mirror grammar rules. ExprCraft's expression(), term(), unary(), and primary() functions each handle one grammar layer. This makes precedence visible in the program structure.

## Advanced: associativity and validation
The loops in expression() and term() implement left associativity without deep recursion for long addition/multiplication chains. Unary signs and nested parentheses use recursion. The evaluator checks division by zero and rejects infinities/NaNs so invalid arithmetic cannot be mistaken for a valid answer.

## Extension exercises
1. Add exponentiation with right associativity.
2. Add a syntax-tree representation instead of immediate evaluation.
3. Add source spans and richer error categories.
4. Add variables with a symbol table.
