# ORION

**C++17 Local Document & Source-Code Search Engine**

ORION is a local-first command-line search engine written in **C++17**. It recursively indexes local source code, text files, and documents, and supports single-word, Boolean (`AND`/`OR`), exact phrase (KMP), and TF-IDF ranked Top-K searches without external databases or network dependencies.

---

## Features

- Recursive directory loading and filtering
- Multi-format text extraction (native text/code, PDF via Poppler, DOC/DOCX via LibreOffice)
- Case-insensitive tokenization and normalization
- Positional Inverted Index for fast word and posting lookups
- Boolean query engine (`AND` precedence over `OR`)
- Exact phrase matching via Knuth-Morris-Pratt (KMP)
- Multi-term TF-IDF relevance ranking with duplicate-term deduplication
- Custom Binary Max Heap for Top-K result selection
- Contextual result snippets with full file paths and scores

---

## Technology Stack

- **Language:** C++17
- **Build & Test:** CMake (`>= 3.16`), CTest
- **External Tools (optional):** Poppler (`pdftotext`), LibreOffice (`soffice`)

---

## Architecture Overview

1. `DocumentLoader` recursively discovers supported files.
2. `TextExtractor` reads native text/source files and invokes `pdftotext` / `soffice` for `.pdf` / `.doc` / `.docx`.
3. `Tokenizer` lowercases and splits text on non-alphanumeric boundaries.
4. `InvertedIndex` maps normalized terms to document IDs and token positions.
5. `QueryProcessor` evaluates Boolean `AND`/`OR` queries (`AND` binds tighter than `OR`).
6. `PhraseMatcher` performs exact KMP substring search.
7. `Ranker` computes multi-term TF-IDF scores.
8. `MaxHeap` extracts the Top-K highest-scoring `SearchResult` items.
9. `SearchEngine` coordinates indexing, querying, ranking, and snippet creation.

---

## Algorithms & Data Structures

| Component | Algorithm / Data Structure | Complexity (per operation) |
| :--- | :--- | :--- |
| `InvertedIndex` | Nested `std::unordered_map` + positional `std::vector<int>` | `O(T)` indexing (`T` = total tokens) |
| `PhraseMatcher` | Knuth-Morris-Pratt (KMP) | `O(N + M)` per document |
| `Ranker` | Smoothed TF-IDF + `unordered_set` term deduplication | `O(Q)` per document (`Q` = unique query terms) |
| `MaxHeap` | Array-backed Binary Max Heap | `O(log H)` push / pop |

---

## Supported File Formats

- **Native Text & Code:** `.txt`, `.c`, `.cc`, `.cpp`, `.h`, `.hpp`, `.md`
- **Documents:** `.pdf` (Poppler `pdftotext`), `.doc`, `.docx` (LibreOffice `soffice`)

---

## Installation (Windows)

1. Install **Visual Studio 2019+** (with *Desktop development with C++*) and **CMake >= 3.16**.
2. *(Optional for PDF/Office)* Install **Poppler** and **LibreOffice**, and add `pdftotext.exe` and `soffice.exe` to your system `PATH`.
3. Verify tools in PowerShell/CMD:
   ```powershell
   where.exe pdftotext
   where.exe soffice
   ```

---

## Build Instructions

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

*(On Linux/macOS: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build && ctest --test-dir build --output-on-failure`)*

---

## Usage & Sample Commands

```text
orion <directory> word <query>
orion <directory> sentence <phrase>
orion <directory> file <query> <topK>
```

```bash
./build/orion ./samples word dijkstra
./build/orion ./samples word "graph AND dijkstra"
./build/orion ./samples sentence "Dijkstra finds shortest paths"
./build/orion ./samples file "graph algorithms" 5
```

---

## Benchmark Results (Release `-O3`, macOS ARM64)

| Dataset (`N` Docs) | Total Tokens | Indexing Time | Indexing Throughput | Ranked `K=10` Avg Latency | Resident Memory |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 100 | 17,974 | 8.57 ms | 11,665 docs/s | 0.68 ms | 2.61 MB |
| 500 | 90,392 | 24.75 ms | 20,203 docs/s | 3.54 ms | 6.11 MB |
| 1,000 | 178,872 | 49.05 ms | 20,387 docs/s | 6.53 ms | 10.08 MB |
| 5,000 | 901,798 | 258.79 ms | 19,320 docs/s | 33.80 ms | 38.73 MB |

---

## Automated Testing Results

- **CTest Suite:** **8 / 8 passed** (`TokenizerTests`, `DocumentLoaderTests`, `InvertedIndexTests`, `QueryProcessorTests`, `PhraseMatcherTests`, `RankerTests`, `MaxHeapTests`, `SearchEngineTests`) in `4.12 s`.

---

## Known Limitations

- `word` mode requires explicit `AND`/`OR` operators between terms (use `file` mode for natural multi-term queries).
- Index is in-memory only and rebuilt on each run.
- `searchFile` scores all documents and computes snippets eagerly before `MaxHeap` Top-K extraction.
- `findDocument(id)` performs an `O(N)` linear scan in `searchWord`.

---

## Future Improvements

- Replace `findDocument(id)` linear scan with an `O(1)` `unordered_map<int, size_t>` lookup.
- Pre-filter `searchFile` candidates via `InvertedIndex` postings and generate snippets lazily for the Top-K results only.
- Add binary index serialization to disk for instant startup on large repositories.
