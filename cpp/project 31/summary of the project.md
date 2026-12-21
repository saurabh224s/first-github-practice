# Project summary — Base64Kit

Base64Kit converts arbitrary bytes to and from the RFC 4648 Base64 representation. It provides a reusable C++20 library and a binary-safe command-line program that reads a file or standard input. Encoding uses the standard 64-character alphabet and `=` padding. Decoding validates four-character blocks, padding position, alphabet membership, and canonical zero pad bits.

**Scope:** standard Base64 alphabet only; no URL-safe alphabet, MIME line wrapping, or whitespace tolerance. Base64 is a reversible representation, not encryption. The project has no third-party dependencies.
