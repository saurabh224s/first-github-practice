# ExprCraft — Architecture and Working Structure

## Data flow
CLI argument → public evaluate() API → recursive-descent parser → finite double result or diagnostic → CLI output.

## Parser layers
- expression: addition and subtraction.
- term: multiplication and division.
- unary: recursive leading plus/minus.
- primary: decimal literal or parenthesized expression.

This grammar encodes precedence structurally: expression calls term, term calls unary, and unary calls primary. Repeated binary operators are evaluated left-to-right.

## Complexity
For an expression containing N input characters, parsing is O(N) time. Parser recursion uses O(D) stack space, where D is nesting/unary depth. The parser does not build an AST, so it evaluates as it parses.

## Error handling
The API returns Result { ok, value, error }. Syntax errors include a byte position. Division by zero and non-finite intermediate/final values are rejected.
