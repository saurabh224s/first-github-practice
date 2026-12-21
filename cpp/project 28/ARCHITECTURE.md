# Architecture and working structure

~~~text
include/argcraft/parser.hpp  Public Options and ParseResult types
src/parser.cpp              Single-pass parser and validation
app/main.cpp                argv adapter and greeting output
tests/test_parser.cpp       Deterministic regression checks
CMakeLists.txt              Library, CLI, and CTest targets
~~~

## Data flow

1. main copies argv[1..argc) into std::vector<std::string>.
2. parse_arguments scans tokens once from left to right.
3. The parser recognizes -- first, then positional tokens, flags, and value-taking options.
4. --name and --times can consume the next token or split an equals-form token.
5. Presence booleans track duplicates independently of option values (important because times=1 is valid and also the default).
6. std::from_chars validates the entire integer token and range.
7. The parser returns ParseResult; the CLI handles diagnostics and formats output.

## Complexity

For A argument tokens and total S bytes across tokens, parsing takes O(A + S) time. The returned positional arguments and copied option strings require O(S) storage. The parser does not mutate its input.

## Error contract

ParseResult::operator bool() is true exactly when error is empty. A failed parse may contain partially populated options; callers must not consume options when the result is false. The CLI prints the diagnostic to stderr and exits with status 2.
