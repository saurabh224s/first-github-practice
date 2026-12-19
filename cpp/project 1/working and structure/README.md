# Working and Structure

## Pipeline
1. Recursively discover regular .txt and .md files.
2. Read each file and tokenize letters/digits into lowercase terms.
3. Build per-document term-frequency maps and document-frequency statistics.
4. Tokenize the query using the same rules.
5. Compute BM25 scores for matching terms.
6. Sort descending by score; break ties by path; return at most the requested limit.

## Layout
```
project/
├── CMakeLists.txt
├── include/pulsesearch/search_engine.hpp
├── src/main.cpp
├── src/search_engine.cpp
└── tests/search_engine_test.cpp
```

## Data structures
Document stores path, content, term-frequency map, and token count. SearchEngine owns documents and document frequencies. SearchResult contains path, score, and preview.

## Ranking
Uses BM25 with baseline k1=1.2 and b=0.75. Rare terms carry more discriminative weight; term frequency saturates; document length is normalized.

## Complexity
For T total tokens, hash-based indexing is approximately O(T) expected time plus filesystem I/O. The straightforward query scorer is O(DQ) for D documents and Q query terms, then O(M log M) sorting for M matches. A production-scale extension should use an inverted posting list to visit candidate documents only.