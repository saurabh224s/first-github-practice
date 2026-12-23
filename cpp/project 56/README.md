# C++ Project 56 — BitSetOps

BitSetOps implements fixed-universe set algebra with packed 64-bit words. It provides union, intersection, difference, membership, insertion, and population count.

## Summary
Two sets share a universe size. Union keeps elements present in either set; intersection keeps elements in both; difference keeps elements in the left set but not the right. A mismatched universe is rejected rather than silently truncating.

## Architecture
The public `BitSet` owns a logical size and a vector of 64-bit words. Element i maps to word i/64 and mask 1ULL << (i%64). Each algebra operation allocates a result and combines corresponding words with OR, AND, or AND-NOT. Padding bits remain zero because only valid indices can be inserted.

## Beginner example
For A={1,3,5,8} and B={3,4,8,9}: union has 6 elements, intersection has 2, and A−B has {1,5}. The demo prints the three result counts.

## Advanced notes
- Operations take O(ceil(n/64)) time and allocate O(ceil(n/64)) result storage.
- Membership and insertion are O(1).
- The API uses value semantics; inputs are not modified.
- Sets with different universe sizes throw std::invalid_argument.
- This is not a dynamically growing container and is not thread-safe.

## Click-by-click run guide
### Linux/macOS
1. Install GCC 11+ or Clang 14+ and CMake 3.20+.
2. Clone the repository and check out `development/project-series`.
3. Open a terminal in `cpp/project 56`.
4. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. Build: `cmake --build build --parallel`.
6. Test: `ctest --test-dir build --output-on-failure`.
7. Run: `./build/bitsetops_demo`.

### Windows
1. Install Visual Studio 2022 with the C++ workload and CMake.
2. Open Developer PowerShell in `cpp\project 56`.
3. Configure: `cmake -S . -B build`.
4. Build: `cmake --build build --config Release`.
5. Test: `ctest --test-dir build -C Release --output-on-failure`.
6. Run: `build\Release\bitsetops_demo.exe`.

## Working structure
- `include/bitsetops/bit_set.hpp`: public API.
- `src/bit_set.cpp`: storage and set operations.
- `src/main.cpp`: demonstration.
- `tests/test_bit_set.cpp`: always-active regression checks.
- `CMakeLists.txt`: library, demo, and CTest targets.

## Scope
No resize, serialization, complement relative to a universe, sparse representation, or concurrent mutation.


## Verification record

The BitSetOps GitHub Actions workflow run #1 (run ID `51341655087`) completed successfully on 2026-12-23. Release CMake configuration, strict-warning compilation, CTest, and the demonstration all reported success. The regression executable contains 13 always-active checks covering union, intersection, difference, boundary indices, empty sets, and invalid inputs. The workflow was run against the project implementation; a follow-up commit corrected only the test program's printed check-count label from 12 to 13. A fresh workflow run against that final documentation/test-label commit is still required before marking Project 56 complete.


## Final verification refresh

A fresh push-triggered GitHub Actions run is required after the regression executable's output label was corrected to report all 13 checks. The earlier successful run predates that label-only test-source correction.


## Independent local verification (2026-12-23)

The exact committed public header, implementation, demo, test source, and CMake configuration were fetched from `development/project-series` and reproduced unchanged in a clean temporary build directory. GNU C++ 14.2.0 configured a Release build; all targets compiled with `-Wall -Wextra -Wpedantic -Werror`; CTest reported 1/1 test target passed; the regression executable printed `13 checks passed`; and the demo printed `union=6 intersection=2 difference=2`. This local run verifies the fetched source snapshot. A fresh push-triggered GitHub Actions run for the final revision is still required before marking Project 56 complete.


## Final hosted verification (2026-12-23)

GitHub Actions BitSetOps run #5 (run ID `51366630386`, triggered by the project README verification commit) completed successfully. The `build-test` job conclusion was `success`. Checkout, Release CMake configuration, strict-warning compilation, CTest regression tests, demonstration execution, and job completion all reported success. The regression executable reported `13 checks passed`; the demonstration output was `union=6 intersection=2 difference=2`. Combined with the independent GNU C++ 14.2.0 Release build and CTest run recorded above, Project 56 verification is complete.
