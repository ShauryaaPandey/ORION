#pragma once

#include "Document.h"
#include "InvertedIndex.h"
#include "Ranker.h"
#include "SearchResult.h"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class SearchEngine {
private:
    std::vector<Document> documents;
    std::unordered_map<int, std::size_t> documentIndexById;
    int nextDocumentId = 1;
    InvertedIndex index;
    Ranker ranker;

    bool isBooleanQuery(const std::string& query) const;
    std::string buildScoringQuery(const std::string& query) const;
    std::vector<int> getCandidateDocumentIds(const std::string& query) const;
    std::vector<SearchResult> rankCandidates(
        const std::vector<int>& candidateIds,
        const std::string& scoringQuery,
        const std::string& snippetQuery,
        std::size_t topK) const;

public:
    SearchEngine();
    SearchEngine(const SearchEngine&) = delete;
    SearchEngine& operator=(const SearchEngine&) = delete;

    void indexDirectory(const std::string& directoryPath);
    void addDocument(const Document& document);

    std::vector<SearchResult> search(
        const std::string& query,
        std::size_t topK = 10) const;

    std::vector<SearchResult> searchPhrase(
        const std::string& phrase,
        std::size_t topK = 10) const;

    std::size_t getDocumentCount() const;
};

