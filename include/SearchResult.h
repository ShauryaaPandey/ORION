#pragma once

#include <string>

struct SearchResult {
    int documentId = 0;
    std::string fileName;
    std::string filePath;
    double score = 0.0;
    std::string snippet;
};