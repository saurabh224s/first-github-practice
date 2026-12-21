# Architecture and working structure

- `include/semverkit/semver.hpp`: public `Version` model and parse/compare API.
- `src/semver.cpp`: strict parser, identifier validation, and precedence comparison.
- `src/main.cpp`: two-argument CLI adapter.
- `tests/test_semver.cpp`: deterministic parser and ordering tests.

Data flow: input string → split build/prerelease/core → validate identifiers and bounded integers → Version value → precedence comparison → CLI result.

Parsing is O(L) in input length. Comparison is O(K + I), where K is the number of prerelease identifiers and I is the total compared identifier length. Storage is O(L).
