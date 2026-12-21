# ArgCraft learning guide: beginner to advanced

## Beginner: process command-line input

C++ exposes command-line tokens through argc and argv. argv[0] is the executable name; this program copies the remaining tokens into strings. A shell has already split the command line, so the parser works on tokens, not raw shell text.

## Intermediate: parse with a state machine

The parser walks the token vector once. It tracks whether option parsing has ended and whether each option has already appeared. Value-taking options support both --name Ada and --name=Ada. The -- marker converts every later token into a positional argument, even if it begins with -.

## Strict numeric conversion

std::from_chars parses the repeat count without locale-dependent behavior or exceptions. Checking both ec and ptr == last rejects overflow and trailing junk such as 3x. The explicit range check enforces 1 through 100.

## Advanced extension exercises

1. Add --help without requiring --name when help is requested.
2. Add a declarative option table to avoid repeated recognition code.
3. Add optional-value and multi-value options with explicit duplicate policies.
4. Add fuzz/property tests that generate token sequences and assert parsing never crashes.
5. Separate diagnostic codes from human-readable messages for localization or machine-readable output.

Keep parser logic independent of terminal output so it can be reused and tested without launching the CLI.
