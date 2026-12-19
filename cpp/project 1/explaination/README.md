# PulseSearch Explained: Beginner to Advanced

## 1. Search engines
A search engine finds documents relevant to a user's words. PulseSearch searches local files and never uploads their contents.

## 2. Tokens
A tokenizer splits text into terms. This implementation treats letters and digits as token characters and lowercases them. It is deliberately simple; production systems need Unicode-aware and language-aware processing.

## 3. TF and DF
Term frequency (TF) counts occurrences in one document. Document frequency (DF) counts how many documents contain a term. Common terms distinguish documents less effectively than rare terms.

## 4. BM25
BM25 combines term frequency, inverse document frequency, and document-length normalization. The IDF component used here is:
`IDF = log(1 + (N - df + 0.5) / (df + 0.5))`
N is the corpus document count and df is the number of documents containing the term. k1=1.2 and b=0.75 are conventional starting parameters, not universal optima.

## 5. C++ concepts
Namespaces organize symbols; classes encapsulate state; structs bundle data; const methods communicate read-only behavior; vectors and unordered_maps provide standard containers; filesystem traverses directories; RAII lets streams and containers manage resources.

## 6. Code flow
The CLI validates arguments, combines query words, indexes the directory, invokes search, and prints ranked results. The public header separates the reusable engine API from implementation.

## 7. Tests
The test creates a temporary three-document corpus, checks index size, verifies the relevant document ranks first, and covers blank queries, no matches, and a zero result limit.

## 8. Advanced extensions
1. Build an inverted index (term → document postings).
2. Persist a versioned index and validate all data before loading.
3. Incrementally re-index changed files using timestamps and hashes.
4. Add Unicode tokenization, stemming, phrase queries, and Boolean operators.
5. Benchmark latency, memory, and ranking quality on a reproducible corpus.
6. Add local embeddings for hybrid vector + lexical retrieval, with model licenses documented.

## 9. Privacy and security
The current app contains no networking. Index only folders you trust. Future index-file loading must validate versions, lengths, and paths as untrusted input.