# Beginner-to-advanced explanation

## Beginner
A delimiter pair opens and closes a group: `(` with `)`, `[` with `]`, and `{` with `}`. Every closer must match the most recently opened delimiter. This last-in-first-out rule makes a stack the natural data structure.

## Intermediate
The scanner visits each byte once. Opening symbols are pushed with their offsets. A closing symbol is rejected if the stack is empty or if it does not match the top entry. Quoted strings temporarily disable delimiter interpretation; backslash escapes prevent an escaped quote from ending a string. A // marker outside a string ignores the remainder of the input.

## Advanced
The algorithm is O(n) time and O(d) stack space. Diagnostics distinguish unexpected closers, mismatches, unclosed openers, and unterminated strings. The lexical policy is intentionally narrower than C++ or JSON grammar: block comments, raw strings, language-specific escapes, and Unicode display-column mapping are not implemented.
