#pragma once

#include "Document.h"

#include <string>
#include <vector>
#include <unordered_map>

class InvertedIndex {
private:
    std::unordered_map<
        std::string,
        std::unordered_map<int, std::vector<int>>
    > index;

    std::size_t documentCount = 0;

public:
    void addDocument(const Document& document);

    std::vector<int> searchWord(const std::string& word) const;

    const std::unordered_map<int, std::vector<int>>*
    getPostings(const std::string& word) const;

    std::size_t getDocumentCount() const;
};