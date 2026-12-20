#include "SearchEngine.h"

#include "QueryProcessor.h"
#include "PhraseMatcher.h"
#include "Ranker.h"
#include "MaxHeap.h"
#include "Tokenizer.h"

#include <algorithm>

bool SearchEngine::indexDirectory(const std::string& path) {
    documents.clear();
    index = InvertedIndex();

    DocumentLoader loader;
    documents = loader.loadDirectory(path);

    for (const auto& document : documents) {
        index.addDocument(document);
    }

    return !documents.empty();
}

const Document* SearchEngine::findDocument(int id) const {
    for (const auto& document : documents) {
        if (document.id == id) {
            return &document;
        }
    }

    return nullptr;
}

std::string SearchEngine::createSnippet(
    const Document& document,
    const std::string& query) const {

    if (document.content.empty()) {
        return "";
    }

    std::string content = document.content;
    std::string normalizedContent = Tokenizer::normalize(content);
    std::string normalizedQuery = Tokenizer::normalize(query);

    std::size_t position =
        normalizedContent.find(normalizedQuery);

    if (position == std::string::npos) {
        position = 0;
    }

    std::size_t start =
        position > 40 ? position - 40 : 0;

    std::size_t length =
        std::min<std::size_t>(160, content.size() - start);

    return content.substr(start, length);
}

std::vector<SearchResult> SearchEngine::searchWord(
    const std::string& query) const {

    std::vector<int> ids =
        QueryProcessor::process(query, index);

    std::vector<SearchResult> results;

    for (int id : ids) {
        const Document* document = findDocument(id);

        if (!document) {
            continue;
        }

        SearchResult result;
        result.documentId = id;
        result.fileName = document->fileName;
        result.filePath = document->filePath;
        result.snippet = createSnippet(*document, query);
        result.score = 1.0;

        results.push_back(result);
    }

    return results;
}

std::vector<SearchResult> SearchEngine::searchSentence(
    const std::string& query) const {

    std::vector<SearchResult> results;

    for (const auto& document : documents) {
        if (PhraseMatcher::search(document.content, query) >= 0) {
            SearchResult result;
            result.documentId = document.id;
            result.fileName = document.fileName;
            result.filePath = document.filePath;
            result.snippet = createSnippet(document, query);
            result.score = 1.0;

            results.push_back(result);
        }
    }

    return results;
}

std::vector<SearchResult> SearchEngine::searchFile(
    const std::string& query,
    int topK) const {

    if (topK <= 0) {
        return {};
    }

    Ranker ranker(index, documents);
    MaxHeap heap;

    for (const auto& document : documents) {
        double score = ranker.calculateScore(query, document);

        if (score <= 0.0) {
            continue;
        }

        SearchResult result;
        result.documentId = document.id;
        result.fileName = document.fileName;
        result.filePath = document.filePath;
        result.score = score;
        result.snippet = createSnippet(document, query);

        heap.push(result);
    }

    std::vector<SearchResult> results;

    while (!heap.empty() &&
           static_cast<int>(results.size()) < topK) {
        results.push_back(heap.pop());
    }

    return results;
}

std::size_t SearchEngine::getDocumentCount() const {
    return documents.size();
}