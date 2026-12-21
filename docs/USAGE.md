# ORION Usage Guide

ORION is a command-line local document and source-code search engine.

## Command Syntax

```bash
./orion <directory> <mode> <query> [topK]
```

- `<directory>`: Path to the folder containing documents to index (scanned recursively).
- `<mode>`: Search mode (`word`, `sentence`, or `file`).
- `<query>`: Word, boolean expression, or phrase to search for (wrap multi-word queries in quotes).
- `[topK]`: Required for `file` mode; maximum number of ranked results to return.

---

## Search Modes

### 1. Word Search (`word`)
Searches for documents matching a single word or a boolean query (`AND` / `OR`).

```bash
./orion ./samples word dijkstra
./orion ./samples word "graph AND dijkstra"
./orion ./samples word "heap OR tree"
```

### 2. Sentence / Phrase Search (`sentence`)
Searches for an exact case-insensitive phrase match using KMP string matching.

```bash
./orion ./samples sentence "Dijkstra finds shortest paths"
```

### 3. Top-K File Search (`file`)
Ranks matching files using multi-term TF-IDF scoring and returns the top `K` results via the Binary Max Heap.

```bash
./orion ./samples file "graph algorithms" 5
```

---

## Boolean Query Rules

In `word` mode, ORION supports `AND` and `OR` operators (case-insensitive):
- `AND` has higher precedence than `OR`.
  - Example: `A OR B AND C` is evaluated as `A OR (B AND C)`.
- Operators must appear between terms (e.g., `"AND graph"` or `"graph OR"` returns no results).

---

## Supported File Formats

ORION recursively indexes regular files with the following extensions:
- **Text & Source Code:** `.txt`, `.cpp`, `.h`, `.hpp`, `.c`, `.cc`, `.md`
- **Documents:** `.pdf` (via `pdftotext`), `.doc`, `.docx` (via LibreOffice `soffice`)

---

## Example Output

```text
Indexing documents...
Indexed 2 documents.

[1] sample.txt
Path: /path/to/ORION/samples/sample.txt
Score: 0.357932
Snippet: ...Dijkstra finds shortest paths in a weighted graph...
```

Each result displays:
1. **Rank & File Name**
2. **Path:** Full file path
3. **Score:** TF-IDF relevance score
4. **Snippet:** Context preview around the matched query

---

## Building & Running

```bash
cmake -S . -B build
cmake --build build
./build/orion ./samples word dijkstra
```