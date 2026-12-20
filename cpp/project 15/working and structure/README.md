# Architecture and working structure

## Components
- `include/textflow/textflow.hpp`: public stream-based API.
- `src/textflow.cpp`: whitespace tokenization, line packing, and long-token splitting.
- `src/main.cpp`: argument validation, file/stdin selection, and error reporting.
- `tests/test_textflow.cpp`: dependency-free executable tests.
- `sample/example.txt`: sample input.
- `CMakeLists.txt`: library, CLI, and CTest targets.

## Data flow
1. The CLI validates the requested width and input source.
2. The library reads one physical input line at a time.
3. An input string stream extracts whitespace-delimited words.
4. Words are appended to the current output line while respecting the width.
5. Full lines are emitted immediately; blank source lines create paragraph separation.
6. The final partial line is emitted at end of input.

## Complexity
For N input bytes, processing is O(N) time. Working memory is O(L + W), where L is the largest physical input line and W is the requested output width. The implementation buffers one source line at a time.
