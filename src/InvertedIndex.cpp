
#include "InvertedIndex.h"
#include "Tokenizer.h"

#include <algorithm>

void InvertedIndex::addDocument(const Document& document) {

    std::vector<std::string> tokens =
        Tokenizer::tokenize(document.content);

    for (std::size_t position = 0;
         position < tokens.size();
         ++position) {

        index[tokens[position]][document.id].push_back(
            static_cast<int>(position)
        );
    }

    ++documentCount;
}

std::vector<int> InvertedIndex::searchWord(
    const std::string& word) const {

    std::string normalized =
        Tokenizer::normalize(word);

    if (normalized.empty()) {
        return {};
    }

    auto it = index.find(normalized);

    if (it == index.end()) {
        return {};
    }

    std::vector<int> result;

    for (const auto& [documentId, positions] : it->second) {
        result.push_back(documentId);
    }

    std::sort(result.begin(), result.end());

    return result;
}

const std::unordered_map<int, std::vector<int>>*
InvertedIndex::getPostings(
    const std::string& word) const {

    std::string normalized =
        Tokenizer::normalize(word);

    if (normalized.empty()) {
        return nullptr;
    }

    auto it = index.find(normalized);

    if (it == index.end()) {
        return nullptr;
    }

    return &it->second;
}

std::size_t InvertedIndex::getDocumentCount() const {
    return documentCount;
}
