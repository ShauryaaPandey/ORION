#pragma once

#include "Document.h"
#include "InvertedIndex.h"

#include <string>
#include <vector>
#include <unordered_map>

class Ranker {
private:
    const InvertedIndex& index;
    const std::vector<Document>& documents;

    double termFrequency(
        const std::string& term,
        const Document& document) const;

    double inverseDocumentFrequency(
        const std::string& term) const;

public:
    Ranker(
        const InvertedIndex& index,
        const std::vector<Document>& documents);

    double calculateTFIDF(
        const std::string& term,
        const Document& document) const;

    double calculateScore(
        const std::string& query,
        const Document& document) const;
};