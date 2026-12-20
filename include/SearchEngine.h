#pragma once

#include "Document.h"
#include "DocumentLoader.h"
#include "InvertedIndex.h"
#include "SearchResult.h"

#include <string>
#include <vector>

class SearchEngine {
private:
    std::vector<Document> documents;
    InvertedIndex index;

    const Document* findDocument(int id) const;

    std::string createSnippet(
        const Document& document,
        const std::string& query) const;

public:
    bool indexDirectory(const std::string& path);

    std::vector<SearchResult> searchWord(
        const std::string& query) const;

    std::vector<SearchResult> searchSentence(
        const std::string& query) const;

    std::vector<SearchResult> searchFile(
        const std::string& query,
        int topK) const;

    std::size_t getDocumentCount() const;
};