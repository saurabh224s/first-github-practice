# Project summary
RunPack implements binary-safe run-length encoding and decoding using byte pairs (count, value). Counts range from 1 to 255; longer runs are split. It provides a reusable C++20 library, stdin/file CLI, CMake build, and regression tests for empty input, repeated bytes, arbitrary binary bytes, 256-byte runs, and malformed streams.
