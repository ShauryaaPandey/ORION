#include "DocumentLoader.h"
#include "Tokenizer.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>

namespace fs = std::filesystem;

std::vector<Document> DocumentLoader::loadDirectory(
    const std::string& directoryPath) {

    std::vector<Document> documents;

    if (!fs::exists(directoryPath) || !fs::is_directory(directoryPath)) {
        return documents;
    }

    int nextId = 1;

    for (const auto& entry : fs::recursive_directory_iterator(
             directoryPath, fs::directory_options::skip_permission_denied)) {

        if (!entry.is_regular_file()) {
            continue;
        }

        std::string extension =
            entry.path().extension().string();

        std::transform(
            extension.begin(), extension.end(),
            extension.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });

        if (extension != ".txt" &&
            extension != ".cpp" &&
            extension != ".h" &&
            extension != ".hpp" &&
            extension != ".c" &&
            extension != ".cc" &&
            extension != ".md") {
            continue;
        }

        std::ifstream file(entry.path(), std::ios::binary);

        if (!file) {
            continue;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();

        Document document;
        document.id = nextId++;
        document.fileName = entry.path().filename().string();
        document.filePath = fs::absolute(entry.path()).string();
        document.extension = extension;
        document.content = buffer.str();
        document.wordCount =
            Tokenizer::tokenize(document.content).size();

        documents.push_back(document);
    }

    return documents;
}