# PathWeave architecture

## Data flow
1. The CLI accepts one path argument and calls the library API.
2. The API rejects NUL bytes, leading separators, and drive prefixes.
3. A single scan splits the input on either slash style.
4. Empty and `.` components are discarded.
5. `..` removes the preceding normal component; it is rejected if no component remains to remove.
6. Remaining components are joined with forward slashes. An empty result becomes `.`.

## Components
- `include/pathweave/path.hpp`: public result type and function declaration.
- `src/path.cpp`: portable lexical normalization.
- `src/main.cpp`: command-line adapter and exit codes.
- `tests/test_path.cpp`: deterministic regression tests.
- `CMakeLists.txt`: library, executable, and CTest targets.

## Design notes
The implementation uses a component stack represented by `std::vector<std::string>`. It never accesses the host filesystem, so output is deterministic across operating systems. Backslashes are treated as separators for portable input; absolute UNC-style paths are rejected because they begin with a separator.

## Complexity
Time is O(B), and auxiliary memory is O(B), where B is the input byte length. No filesystem I/O occurs.
