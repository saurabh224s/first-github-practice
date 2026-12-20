# GlobScout: Beginner-to-Advanced Explanation

## Beginner
A wildcard is a compact way to describe several possible strings. In GlobScout, `*.txt` matches `notes.txt`; `?` stands for exactly one byte.

## Intermediate
The matcher processes a pattern and candidate together. A literal must equal the next candidate byte. A question mark consumes one byte. A star can consume zero bytes or keep consuming bytes while the current state remains reachable.

## Advanced
A full two-dimensional dynamic-programming table would require O(P × N) memory. GlobScout keeps only two rows, reducing auxiliary memory to O(N) while preserving O(P × N) time. Adjacent stars are collapsed because `**` has the same language as `*`. Backslash escapes the next byte, and a dangling escape is rejected rather than silently reinterpreted.

Matching is deliberately byte-based: UTF-8 multibyte characters may be consumed as multiple bytes. Unicode grapheme-aware matching is outside this project's scope.
