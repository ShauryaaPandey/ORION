#include "SearchEngine.h"
#include "DocumentLoader.h"
#include "MaxHeap.h"
#include "PhraseMatcher.h"
#include "QueryProcessor.h"
#include "Tokenizer.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <unordered_set>

namespace {

std::string toUpperAscii(const std::string& text) {
    std::string upper = text;
    std::transform(
        upper.begin(),
        upper.end(),
        upper.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });
    return upper;
}

std::string trimWhitespace(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }

    std::size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return text.substr(start, end - start);
}

} // namespace

SearchEngine::SearchEngine()
    : ranker(index, documents) {}

void SearchEngine::addDocument(const Document& document) {
    if (documentIndexById.find(document.id) != documentIndexById.end()) {
        return;
    }

    Document copy = document;

    if (copy.wordCount == 0 && !copy.content.empty()) {
        copy.wordCount = Tokenizer::tokenize(copy.content).size();
    }

    if (copy.id >= nextDocumentId) {
        nextDocumentId = copy.id + 1;
    }

    documentIndexById[copy.id] = documents.size();
    documents.push_back(copy);
    index.addDocument(documents.back());
}

void SearchEngine::indexDirectory(const std::string& directoryPath) {
    DocumentLoader loader;
    std::vector<Document> loadedDocuments = loader.loadDirectory(directoryPath);

    for (auto& doc : loadedDocuments) {
        if (documentIndexById.find(doc.id) != documentIndexById.end()) {
            doc.id = nextDocumentId++;
        }
        addDocument(doc);
    }
}

bool SearchEngine::isBooleanQuery(const std::string& query) const {
    std::istringstream stream(query);
    std::string token;

    while (stream >> token) {
        std::string upper = toUpperAscii(token);
        if (upper == "AND" || upper == "OR") {
            return true;
        }
    }

    return false;
}

std::string SearchEngine::buildScoringQuery(const std::string& query) const {
    if (!isBooleanQuery(query)) {
        return query;
    }

    std::istringstream stream(query);
    std::string token;
    std::string scoringQuery;

    while (stream >> token) {
        std::string upper = toUpperAscii(token);
        if (upper == "AND" || upper == "OR") {
            continue;
        }

        if (!scoringQuery.empty()) {
            scoringQuery += ' ';
        }
        scoringQuery += token;
    }

    return scoringQuery;
}

std::vector<int> SearchEngine::getCandidateDocumentIds(
    const std::string& query) const {

    if (isBooleanQuery(query)) {
        return QueryProcessor::process(query, index);
    }

    std::vector<std::string> terms = Tokenizer::tokenize(query);
    std::unordered_set<std::string> uniqueTerms;
    std::unordered_set<int> candidateSet;

    for (const auto& term : terms) {
        if (!uniqueTerms.insert(term).second) {
            continue;
        }

        std::vector<int> matches = index.searchWord(term);
        for (int docId : matches) {
            candidateSet.insert(docId);
        }
    }

    std::vector<int> candidates(candidateSet.begin(), candidateSet.end());
    std::sort(candidates.begin(), candidates.end());
    return candidates;
}

std::vector<SearchResult> SearchEngine::rankCandidates(
    const std::vector<int>& candidateIds,
    const std::string& scoringQuery,
    const std::string& snippetQuery,
    std::size_t topK) const {

    if (candidateIds.empty() || topK == 0) {
        return {};
    }

    MaxHeap maxHeap;
    std::unordered_set<int> seenIds;

    for (int docId : candidateIds) {
        if (!seenIds.insert(docId).second) {
            continue;
        }

        auto it = documentIndexById.find(docId);
        if (it == documentIndexById.end()) {
            continue;
        }

        const Document& doc = documents[it->second];
        double score = ranker.calculateScore(scoringQuery, doc);

        if (score <= 0.0) {
            continue;
        }

        SearchResult result;
        result.documentId = doc.id;
        result.fileName = doc.fileName;
        result.filePath = doc.filePath;
        result.score = score;
        result.snippet = SearchResult::generateSnippet(
            doc.content,
            snippetQuery
        );

        maxHeap.push(result);
    }

    std::vector<SearchResult> topResults;
    std::size_t limit = std::min(topK, maxHeap.size());
    topResults.reserve(limit);

    while (!maxHeap.empty() && topResults.size() < limit) {
        topResults.push_back(maxHeap.pop());
    }

    return topResults;
}

std::vector<SearchResult> SearchEngine::search(
    const std::string& query,
    std::size_t topK) const {

    if (topK == 0 || documents.empty()) {
        return {};
    }

    std::string trimmedQuery = trimWhitespace(query);
    if (trimmedQuery.empty() || Tokenizer::tokenize(trimmedQuery).empty()) {
        return {};
    }

    std::vector<int> candidates = getCandidateDocumentIds(trimmedQuery);
    if (candidates.empty()) {
        return {};
    }

    std::string scoringQuery = buildScoringQuery(trimmedQuery);
    if (Tokenizer::tokenize(scoringQuery).empty()) {
        return {};
    }

    return rankCandidates(candidates, scoringQuery, trimmedQuery, topK);
}

std::vector<SearchResult> SearchEngine::searchPhrase(
    const std::string& phrase,
    std::size_t topK) const {

    if (topK == 0 || documents.empty()) {
        return {};
    }

    std::string trimmedPhrase = trimWhitespace(phrase);
    if (trimmedPhrase.empty() || Tokenizer::tokenize(trimmedPhrase).empty()) {
        return {};
    }

    std::vector<int> matchingIds;
    for (const auto& doc : documents) {
        if (PhraseMatcher::search(doc.content, trimmedPhrase) != -1) {
            matchingIds.push_back(doc.id);
        }
    }

    return rankCandidates(matchingIds, trimmedPhrase, trimmedPhrase, topK);
}

std::size_t SearchEngine::getDocumentCount() const {
    return documents.size();
}

