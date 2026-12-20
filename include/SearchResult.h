#pragma once

#include <cstddef>
#include <string>

struct SearchResult {
    int documentId = 0;
    std::string fileName;
    std::string filePath;
    double score = 0.0;
    std::string snippet;

    static std::string generateSnippet(
        const std::string& content,
        const std::string& query,
        std::size_t maxLength = 120);
};