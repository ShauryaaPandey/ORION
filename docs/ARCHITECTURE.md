# ORION Architecture

ORION is a C++17 local document and source-code search engine.

## Processing Pipeline

1. DocumentLoader scans directories recursively.
2. TextExtractor extracts document text.
3. Tokenizer normalizes and tokenizes text.
4. InvertedIndex stores word positions for each document.
5. QueryProcessor executes AND and OR queries.
6. PhraseMatcher performs KMP-based phrase matching.
7. Ranker calculates TF-IDF relevance scores.
8. MaxHeap retrieves the highest-scoring results.
9. SearchEngine coordinates the components.
10. CLI displays results.

## Supported Formats

- TXT
- C
- C++
- H
- HPP
- MD
- PDF
- DOC
- DOCX

PDF extraction uses Poppler.
DOC and DOCX conversion uses LibreOffice.