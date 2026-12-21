# SemVerKit — C++ Project 22

SemVerKit parses and compares Semantic Versioning 2.0.0 strings. It provides a small C++20 library and CLI with no third-party runtime dependencies.

## Features
- Parse major.minor.patch numeric core values.
- Validate prerelease and build identifiers.
- Enforce no leading zeroes in core numbers and numeric prerelease identifiers.
- Compare prerelease identifiers using SemVer precedence rules.
- Ignore build metadata when comparing precedence.
- Reject malformed input and numeric overflow.

## Scope
The utility implements SemVer 2.0.0 parsing and precedence, not package resolution or version-range expressions.
