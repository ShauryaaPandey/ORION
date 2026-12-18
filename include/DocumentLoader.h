#pragma once

#include "Document.h"
#include <string>
#include <vector>

class DocumentLoader {
public:
    std::vector<Document> loadDirectory(const std::string& directoryPath);
};