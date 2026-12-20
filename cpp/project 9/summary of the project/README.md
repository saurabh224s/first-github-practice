# HashTrail — Project 9

HashTrail is a local C++20 command-line utility that calculates SHA-256 checksums for files and verifies a file against an expected digest. It helps detect accidental or malicious file changes when the expected digest comes from a trusted channel.

## Features
- Hash arbitrary binary files (not just text) using SHA-256.
- Verify a supplied 64-character hexadecimal digest.
- Distinguish match (exit 0), mismatch (exit 1), and usage/read errors (exit 2).
- Expose a small reusable C++ API.
- No third-party runtime dependencies and no network access.

## Security scope
SHA-256 is an integrity hash, not encryption or authentication. A digest alone does not prove who created a file. Obtain expected hashes through an authenticated, trusted channel. The implementation currently reads the complete file into memory, so very large files can require substantial memory; streaming is a future enhancement.
