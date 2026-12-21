# ORION

**C++17 Local Document & Source-Code Search Engine**

ORION is a lightweight, local-first command-line search engine written in C++17. It recursively indexes local text files, source code, and documents, then supports word, boolean, phrase, and ranked Top-K searches without any external database or network dependency.

---

## Features

- **Word & Boolean Search:** Fast lookup via an `InvertedIndex` with positional postings, supporting `AND` and `OR` queries (`AND` precedence over `OR`).
- **Sentence / Phrase Search:** Exact case-insensitive phrase matching powered by the Knuth-Morris-Pratt (KMP) algorithm (`PhraseMatcher`).
- **Multi-Term TF-IDF Ranking:** Scores documents across unique query terms using term frequency and smoothed inverse document frequency (`Ranker`).
- **Top-K Extraction:** Uses a custom Binary Max Heap (`MaxHeap`) to return the highest-scoring results first.
- **Contextual Snippets:** Generates readable single-line snippets centered around matched phrases or query terms (`SearchResult`).
- **Multi-Format Extraction:** Reads native text/code files directly and extracts text from PDF and Word documents via `pdftotext` and LibreOffice (`TextExtractor`, `DocumentLoader`).

---

## Supported File Formats

- **Text & Source Code:** `.txt`, `.cpp`, `.h`, `.hpp`, `.c`, `.cc`, `.md`
- **Documents:** `.pdf`, `.doc`, `.docx`

---

## Prerequisites

- **C++17 compiler** (`g++`, `clang++`, or MSVC)
- **CMake** `>= 3.16`
- **Optional external tools** (only needed for PDF/DOC/DOCX indexing):
  - Poppler (`pdftotext` in `PATH`) for `.pdf`
  - LibreOffice (`soffice` in `PATH`) for `.doc` and `.docx`

---

## Build & Run

```bash
cmake -S . -B build
cmake --build build
```

Run tests:
```bash
ctest --test-dir build --output-on-failure
```

Run searches:
```bash
./build/orion ./samples word dijkstra
./build/orion ./samples word "graph AND dijkstra"
./build/orion ./samples sentence "Dijkstra finds shortest paths"
./build/orion ./samples file "graph algorithms" 5
```

For full CLI details and examples, see [docs/USAGE.md](docs/USAGE.md).

---

## Project Structure

```text
ORION/
├── CMakeLists.txt
├── include/          # Public headers (Document, Index, Ranker, MaxHeap, SearchEngine, ...)
├── src/              # C++17 implementations and CLI entry point (main.cpp)
├── tests/            # Module unit and integration tests
├── samples/          # Sample files for testing searches
└── docs/             # Project documentation (USAGE.md, ARCHITECTURE.md, DSA.md, INSTALLATION.md)
```

---

## Technology Stack

- **Language:** C++17
- **Build System:** CMake / CTest
- **Version Control:** Git & GitHub

---

## Developers

- **Shauryaa:** Document loading, text extraction, tokenization, inverted index, boolean query processing, KMP phrase matching
- **codedaily04:** Search result model & snippets, custom Binary Max Heap, TF-IDF ranking, search engine integration
