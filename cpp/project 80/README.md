# C++ Project 80 — ByteOverlap

## Summary
ByteOverlap counts the number of **distinct byte values** shared by two sorted byte sequences. Repeated occurrences count once: `{2,2,2}` and `{2}` have one distinct common value.

```text
Left:  01 02 02 03 05 08 08
Right: 02 02 04 05 05 09
Result: distinct_common_values=2
```

## Architecture and working structure
- `include/codec/byte_overlap.hpp`: reusable API.
- `src/byte_overlap.cpp`: sorted-input validation, duplicate-run skipping, and two-pointer scan.
- `src/main.cpp`: runnable example.
- `tests/test_byte_overlap.cpp`: 16 always-active regression checks.
- `CMakeLists.txt`: dependency-free C++20 build and CTest registration.
- `.github/workflows/byte-overlap.yml`: hosted build/test workflow.

## Beginner-to-advanced explanation
Because both inputs are sorted, compare the current values. If the left value is smaller, no later right value can match it, so skip its entire duplicate run. Apply the symmetric rule when the right value is smaller. When values match, increment the answer once and skip both complete runs. This counts distinct shared values, not total shared multiplicity.

Both inputs are validated with `std::is_sorted`; unsorted data throws `std::invalid_argument`. The vectors are accepted by const reference and are not modified. Validation and scanning take O(n + m) time. Only indices and a counter are used, so auxiliary space is O(1).

## API
```cpp
std::size_t byte_overlap::count_distinct_common_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right);
```

## Click-by-click run guide
1. Install a C++20 compiler, CMake 3.20+, and Git.
2. Clone the repository and checkout `development/project-series`.
3. Open a terminal/PowerShell in the repository root.
4. Configure: `cmake -S "cpp/project 80" -B "cpp/project 80/build" -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build "cpp/project 80/build" --parallel`.
6. Test: `ctest --test-dir "cpp/project 80/build" --output-on-failure`.
7. Run Linux/macOS: `"cpp/project 80/build/byte_overlap_demo"`.
8. Run Windows: `cpp/project 80/build/Release/byte_overlap_demo.exe`.

On Windows, install Visual Studio Community with **Desktop development with C++**. On macOS, install Xcode Command Line Tools. On Linux, install GCC or Clang, CMake, and Git through the distribution package manager.

## Regression coverage
16 checks cover empty inputs, no overlap, full overlap, one-sided and repeated overlap, unequal duplicate frequencies, interior/end matches, byte boundaries 0 and 255, unsorted-input rejection on either side, and input immutability.

## Verification status
Local verification completed on 2026-12-25 with GNU C++ 14.2.0, CMake Release, and `-Wall -Wextra -Wpedantic -Werror`. Configure and build succeeded; CTest passed 1/1; the test executable reported `16 checks passed`; the demo printed `distinct_common_values=2`. The diagnostic newline in the first test-file commit was corrected in commit `144c0c08b4041162784562e52084154b3658c22d` before this corrected test snapshot was fetched. GitHub Actions run #2 (`51692741630`) was queued for the corrected revision and has not yet reported a conclusion; hosted verification remains pending.
