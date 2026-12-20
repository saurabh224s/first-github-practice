# IniCraft — Project 8

IniCraft is a dependency-free C++20 INI configuration parser and validator. It reads section/key/value settings, supports `; ` and `#` full-line comments, trims surrounding whitespace, preserves values containing additional `=` characters, and reports malformed headers, assignments, invalid keys, and duplicate keys with source line numbers.

## Features
- Parse named sections and the default (unnamed) section.
- Retrieve a value by section and key through a safe optional result.
- Validate an INI file from the command line.
- Print section/key counts or retrieve one setting with `--get`.
- Handle LF and CRLF line endings and empty values.
- No network access or third-party runtime dependencies.

## Scope and limitations
This is a documented INI subset, not every vendor dialect. It does not support inline comments, multiline values, interpolation, escape processing, or typed conversions. Duplicate keys are errors; the first value is retained. Section and key names are case-sensitive.
