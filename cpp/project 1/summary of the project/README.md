# Project 1 Summary — PulseSearch
PulseSearch is a local-first command-line search engine for personal notes and technical documents. It recursively reads Markdown (.md) and plain-text (.txt) files and ranks results using BM25, a probabilistic information-retrieval algorithm.

## Features
- Recursive local file indexing; no network upload.
- Case-insensitive alphanumeric tokenization.
- Per-document term frequency and corpus document frequency.
- BM25 scoring, deterministic ordering, result limit, and previews.
- C++20, CMake, and CTest; no third-party runtime dependencies.

## Requirements
A C++20 compiler (GCC 11+, Clang 13+, or recent MSVC) and CMake 3.20+.

## Current limitations
The index is rebuilt in memory on each run. No persistent index, incremental updates, stemming, Unicode-aware tokenizer, embeddings, fuzzy search, or GUI are implemented. This is lexical search, not neural semantic search.

Example: `pulsesearch ./notes "memory management"`.