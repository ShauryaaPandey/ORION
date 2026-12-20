#include "Ranker.h"
#include "Tokenizer.h"

#include <cmath>
#include <unordered_set>

Ranker::Ranker(
    const InvertedIndex& indexRef,
    const std::vector<Document>& docs)
    : index(indexRef), documents(docs) {}

double Ranker::termFrequency(
    const std::string& term,
    const Document& document) const {

    if (term.empty() || document.content.empty()) {
        return 0.0;
    }

    std::size_t totalTokens = document.wordCount;
    if (totalTokens == 0) {
        totalTokens = Tokenizer::tokenize(document.content).size();
    }

    if (totalTokens == 0) {
        return 0.0;
    }

    const auto* postings = index.getPostings(term);
    if (!postings) {
        return 0.0;
    }

    auto it = postings->find(document.id);
    if (it == postings->end()) {
        return 0.0;
    }

    return static_cast<double>(it->second.size()) /
           static_cast<double>(totalTokens);
}

double Ranker::inverseDocumentFrequency(
    const std::string& term) const {

    if (term.empty() || documents.empty()) {
        return 0.0;
    }

    const auto* postings = index.getPostings(term);

    if (!postings || postings->empty()) {
        return 0.0;
    }

    double totalDocuments =
        static_cast<double>(documents.size());

    double matchingDocuments =
        static_cast<double>(postings->size());

    return std::log(
        1.0 + totalDocuments / matchingDocuments);
}

double Ranker::calculateTFIDF(
    const std::string& term,
    const Document& document) const {

    std::vector<std::string> tokens = Tokenizer::tokenize(term);

    if (tokens.size() != 1) {
        return 0.0;
    }

    const std::string& normalized = tokens[0];

    return termFrequency(normalized, document) *
           inverseDocumentFrequency(normalized);
}

double Ranker::calculateScore(
    const std::string& query,
    const Document& document) const {

    if (query.empty() || document.content.empty() || documents.empty()) {
        return 0.0;
    }

    std::vector<std::string> terms =
        Tokenizer::tokenize(query);

    if (terms.empty()) {
        return 0.0;
    }

    std::unordered_set<std::string> uniqueTerms;
    double score = 0.0;

    for (const auto& term : terms) {
        if (uniqueTerms.insert(term).second) {
            score += calculateTFIDF(term, document);
        }
    }

    return score;
}