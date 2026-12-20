# DirAtlas — Project Summary
DirAtlas is a local-first C++20 command-line utility that inventories a directory. It reports regular-file count, child-directory count, total file bytes, and counts grouped by filename extension. The user can inspect only the immediate directory or opt into recursive traversal.
## Features
- Non-recursive and recursive inspection.
- Counts regular files and directories; ignores special files.
- Reports aggregate file sizes using 64-bit counters.
- Groups files by extension, including an explicit bucket for extensionless files.
- Reusable library API and a small CLI.
- Uses `std::filesystem`; no third-party runtime dependencies or network access.
## Scope and limitations
This is an inventory, not a backup or security scanner. It does not follow directory symlinks intentionally, does not hash file contents, and does not guarantee a snapshot while the filesystem is changing. Permission-denied entries are skipped. Individual files whose size cannot be read are omitted from file and byte totals. Filesystem errors opening the requested root are reported.
