# SemVerKit: beginner to advanced

## Beginner
A semantic version has three numeric parts: major.minor.patch. For example, 2.4.1 means major 2, minor 4, patch 1. A prerelease suffix such as -rc.1 comes before the final release.

## Intermediate
The parser validates each component instead of accepting loosely formatted numbers. Core numbers cannot have leading zeroes. Prerelease and build metadata contain dot-separated ASCII alphanumeric-or-hyphen identifiers. Numeric prerelease identifiers cannot have leading zeroes.

## Advanced
Precedence compares major, minor, and patch first. A stable release outranks its prereleases. Prerelease identifiers compare left-to-right: numeric identifiers compare numerically; numeric identifiers rank below nonnumeric identifiers; text identifiers compare lexically. If all shared identifiers match, the shorter list has lower precedence. Build metadata never affects precedence.

The implementation compares numeric prerelease identifiers by digit length and lexical order, avoiding integer conversion overflow.
