#include "Ranker.h"
#include "Tokenizer.h"

#include <cmath>
#include <algorithm>

Ranker::Ranker(
    const InvertedIndex& indexRef,
    const std::vector<Document>& docs)
    : index(indexRef), documents(docs) {}

double Ranker::termFrequency(
    const std::string& term,
    const Document& document) const {

    std::vector<std::string> tokens =
        Tokenizer::tokenize(document.content);

    if (tokens.empty()) {
        return 0.0;
    }

    int count = 0;

    for (const auto& token : tokens) {
        if (token == term) {
            ++count;
        }
    }

    return static_cast<double>(count) / tokens.size();
}

double Ranker::inverseDocumentFrequency(
    const std::string& term) const {

    const auto* postings = index.getPostings(term);

    if (!postings || documents.empty()) {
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

    std::string normalized = Tokenizer::normalize(term);

    return termFrequency(normalized, document) *
           inverseDocumentFrequency(normalized);
}

double Ranker::calculateScore(
    const std::string& query,
    const Document& document) const {

    std::vector<std::string> terms =
        Tokenizer::tokenize(query);

    double score = 0.0;

    for (const auto& term : terms) {
        score += calculateTFIDF(term, document);
    }

    return score;
}