# DurationKit: beginner to advanced

## Beginner
A duration is an amount of elapsed time. DurationKit accepts a compact form such as 1h30m and converts it to milliseconds.

## Intermediate
The parser reads a decimal integer followed by a unit. Supported units are days (d), hours (h), minutes (m), seconds (s), and milliseconds (ms). Units must be unique and ordered from largest to smallest. The longer suffix ms is matched before m.

## Advanced
Each component is converted using a fixed millisecond multiplier. Before multiplication and addition, the parser checks against INT64_MAX to prevent signed overflow. It writes the caller's result only after the entire string has been validated. std::from_chars provides locale-independent integer parsing. This is elapsed-time parsing, not calendar arithmetic; months and years are intentionally unsupported.
