# DirAtlas — Beginner-to-Advanced Explanation
## Beginner: what it does
A directory contains files and folders. DirAtlas walks that directory and adds up simple facts: how many files exist, how many folders exist, how many bytes the files occupy, and how many files use each extension.
## Intermediate: the C++ pieces
The program uses `std::filesystem::path` to represent paths and `directory_iterator` to visit one directory level. `recursive_directory_iterator` visits descendants too. A `directory_entry` exposes metadata such as whether an entry is a regular file and its size. `std::map` keeps extension groups ordered.
## Advanced: resource and failure behavior
The program does not load file contents, so memory use is independent of file sizes. The iterator is consumed incrementally. `std::error_code` overloads let metadata checks handle inaccessible or disappearing entries without throwing for every entry. The root itself is validated up front. The report is an observation over time, not an atomic filesystem snapshot; concurrent changes can affect results.
## Further exercises
1. Add JSON output with proper escaping.
2. Add `--max-depth N` and test its boundary behavior.
3. Add an option to include hidden files (document platform-specific naming conventions).
4. Add a CSV export mode.
5. Add tests for empty directories and zero-byte files.
