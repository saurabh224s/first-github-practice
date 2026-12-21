# PathWeave: beginner-to-advanced guide

## Beginner: what is normalization?
Different strings can describe the same relative path. For example, `docs/./guide//start.md` contains a current-directory marker and repeated separators. PathWeave reduces it to `docs/guide/start.md`.

## Components
A path is split into components. A normal name is pushed onto a stack. A `.` component means “stay here” and is ignored. A `..` component means “go to the parent”, so the most recent normal component is removed.

## Root-escape prevention
For a relative path, `../private` would leave the logical starting directory. PathWeave rejects it. The same applies to `a/../../private`: the first parent removes `a`, but the second would escape the root.

Absolute paths and Windows drive prefixes are rejected so the API has one clear relative-path contract.

## Intermediate: why a stack?
The stack makes parent resolution straightforward: append names, pop for `..`. Each component is visited once, giving linear scanning time. The vector stores only components still present in the final result.

## Advanced: important limitation
This is lexical normalization, not secure filesystem containment. A symlink inside a directory can point outside it, and lexical checks cannot detect that. For security-sensitive file access, combine validation with platform-appropriate directory-handle-based operations and avoid check-then-open races.

## Build concepts
CMake builds a reusable static library, a CLI, and a CTest executable. The public header is separate from implementation so other C++ programs can link the library without depending on CLI code.
