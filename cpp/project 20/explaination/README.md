# Learn GlobScout: beginner to advanced

## 1. Beginner: wildcard matching
A wildcard pattern describes a family of strings. For example, `*.txt` means any sequence of bytes followed by `.txt`. The star can match no bytes, so `.txt` itself also matches. The question mark is narrower: `a?c` matches `abc` but not `ac` or `abbc`.

GlobScout compares a pattern with a candidate string. It does not search folders or list files.

## 2. Intermediate: escaping
Backslash makes the next byte literal. Thus the pattern `file\?.txt` matches candidate `file?.txt`, while an unescaped question mark consumes any one byte. A final backslash is incomplete syntax and is rejected.

Patterns are converted to typed tokens before matching. A literal control byte remains a literal token and cannot collide with an internal escape marker.

## 3. Dynamic programming
Imagine a grid. Rows represent prefixes of the tokenized pattern; columns represent prefixes of the candidate. Each cell answers whether those two prefixes match.

For a literal byte, both sides advance by one and the bytes must be equal. For `?`, both sides advance by one without comparing values. For `*`, either the star matches nothing (use the previous row at the same column) or consumes another candidate byte (use the current row's previous column).

Only two rows are stored because each row depends on the preceding row and, for a star, its own preceding cell. This rolling-row technique reduces auxiliary memory to O(N).

## 4. Advanced considerations
If P is token count and N is candidate length, matching takes O(P×N) time and O(N) dynamic-programming memory. Token storage adds O(P). Consecutive stars are collapsed because `**` has the same matching language as `*`.

The matcher is byte-oriented. UTF-8 characters occupying multiple bytes may therefore require multiple question marks. This avoids locale and Unicode-normalization dependencies and keeps the API predictable.

Possible extensions include filesystem traversal, path-separator-aware matching, character classes, configurable case folding, or Unicode-aware matching. Those features are outside the current contract and should be introduced with explicit semantics and tests.

## 5. Experiments
- Compare `a?c` against `abc`, `ac`, and `abbc`.
- Compare `a*c` against `ac` and `abbbc`.
- Use an escaped star to match a literal asterisk.
- Pass a pattern ending in backslash and observe the diagnostic and exit code 2.

These experiments connect the syntax to tokenization and the dynamic-programming rules.
