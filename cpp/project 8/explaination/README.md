# IniCraft explanation: beginner to advanced

## 1. What is an INI file?
An INI file stores settings as `key = value` pairs. A section header such as `[server]` groups related settings. Lines beginning with `; ` or `#` are comments in this project's supported subset.

## 2. Public data model
`Document` owns a map from section names to maps of key/value strings. The empty section name represents settings before the first section. `get()` returns `std::optional<std::string>`: a value when present, or `std::nullopt` when absent.

## 3. Parsing strategy
The parser walks newline-delimited views of the input. It trims surrounding whitespace, ignores blank/comment lines, recognizes bracketed section headers, and splits assignments at the first equals sign. Splitting only once allows values such as URLs to contain `=`.

## 4. Diagnostics
Every diagnostic stores a 1-based source line and a human-readable explanation. Duplicate keys are rejected instead of silently overwriting earlier configuration.

## 5. C++ concepts used
- `std::string_view` avoids copying each input slice during scanning.
- `std::map` provides deterministic ordering and logarithmic lookup.
- `std::optional` models missing values without sentinel strings.
- Structured bindings make section iteration readable.
- `const` member functions communicate non-mutating lookup.

## 6. Advanced extensions
Possible next steps include typed integer/boolean getters, inline-comment rules, quoted values, source spans, configurable duplicate-key policies, fuzz testing, and streaming input. Add each extension with tests before changing the grammar. For untrusted files, consider explicit maximum file size and section/key count limits.
