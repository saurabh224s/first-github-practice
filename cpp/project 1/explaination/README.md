# PulseSearch Explained: Beginner to Advanced

## 1. What problem does a search engine solve?
A search engine finds documents relevant to a user's words. PulseSearch searches files on your computer and does not upload their contents.

## 2. How text becomes searchable: tokenization
A tokenizer splits text into terms. This implementation treats letters and digits as token characters and lowercases them, so `MEMORY` and `memory` match. Punctuation separates tokens. This is deliberately simple; production systems need Unicode-aware and language-aware processing.

## 3. Term frequency and document frequency
- **Term frequency (TF):** how often a term appears in one document.
- **Document frequency (DF):** how many documents contain a term at least once.

A term repeated in one document can be useful, but a term present in every document is not very discriminative.

## 4. BM25 ranking
BM25 combines term frequency, inverse document frequency, and document-length normalization. The IDF component used here is:

`IDF = log(1 + (N - df + 0.5) / (df + 0.5))`

Here, `N` is the number of documents and `df` is the number of documents containing the term. The implementation uses `k1 = 1.2` and `b = 0.75` as conventional starting parameters, not universal optima.

Term-frequency saturation prevents repeated occurrences from increasing a score without bound. Length normalization helps avoid automatically favoring long documents simply because they contain more words.

## 5. C++ concepts used in the project
- **Namespaces** group related symbols under `pulsesearch`.
- **Classes** encapsulate the search engine's state and operations.
- **Structs** bundle result and document data.
- **Const methods** communicate that a method does not modify the engine.
- **Vectors** store documents and result lists.
- **Unordered maps** provide expected constant-time term-frequency lookups.
- **Filesystem** traverses directories portably.
- **RAII** lets streams and containers manage resources through object lifetimes.

## 6. Follow the code path
The CLI validates its arguments, combines query words, indexes the requested directory, invokes the search engine, and prints ranked results. The public header separates the reusable engine API from its implementation. The index is rebuilt each time the program starts.

## 7. Tests and why they matter
The test builds a temporary nested corpus and checks supported extensions, recursive indexing, case-insensitive queries, ranking, result previews and truncation, empty and punctuation-only queries, absent terms, zero/one result limits, replacement of an existing index, and clearing stale state when a later index operation points to a missing directory. Tests use explicit checks rather than `assert`, so checks remain active in Release builds where `NDEBUG` is normally defined.

## 8. Performance and next-level architecture
For `T` total tokens, hash-based indexing is approximately `O(T)` expected time plus filesystem I/O. The straightforward query scorer is `O(DQ)` for `D` documents and `Q` query terms, followed by `O(M log M)` sorting for `M` matches. A production-scale extension should use an inverted posting list (term → matching documents) to visit candidate documents only.

Advanced extensions:
1. Build an inverted index with document IDs and term frequencies.
2. Persist a versioned index and validate all data before loading.
3. Incrementally re-index changed files using timestamps and content hashes.
4. Add Unicode tokenization, stemming, phrase queries, and Boolean operators.
5. Benchmark latency, memory, and ranking quality on a reproducible corpus.
6. Add local embeddings for hybrid vector + lexical retrieval, with model licenses documented.

## 9. Privacy and security
The current application contains no networking. Index only folders you trust. If a future version loads an index file, validate its format version, lengths, and paths as untrusted input.
