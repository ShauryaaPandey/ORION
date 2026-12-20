
#include "DocumentLoader.h"
#include "Tokenizer.h"
#include "TextExtractor.h"

#include <filesystem>
#include <algorithm>
#include <cctype>
#include <system_error>

namespace fs = std::filesystem;

std::vector<Document> DocumentLoader::loadDirectory(
    const std::string& directoryPath) {

    std::vector<Document> documents;

    std::error_code ec;
    fs::path root(directoryPath);

    if (!fs::exists(root, ec) || ec ||
        !fs::is_directory(root, ec) || ec) {
        return documents;
    }

    int nextId = 1;

    fs::recursive_directory_iterator it(
        root,
        fs::directory_options::skip_permission_denied,
        ec
    );

    fs::recursive_directory_iterator end;

    while (it != end) {

        if (ec) {
            ec.clear();
            it.increment(ec);
            continue;
        }

        const fs::directory_entry& entry = *it;
        std::error_code entryError;

        if (entry.is_regular_file(entryError) && !entryError) {

            std::string extension =
                entry.path().extension().string();

            std::transform(
                extension.begin(), extension.end(),
                extension.begin(),
                [](unsigned char c) {
                    return static_cast<char>(std::tolower(c));
                }
            );

            bool supported =
                extension == ".txt" ||
                extension == ".cpp" ||
                extension == ".h" ||
                extension == ".hpp" ||
                extension == ".c" ||
                extension == ".cc" ||
                extension == ".md" ||
                extension == ".pdf" ||
                extension == ".doc" ||
                extension == ".docx";

            if (supported) {

                std::string content =
                    TextExtractor::extract(
                        entry.path().string()
                    );

                if (!content.empty()) {

                    Document document;

                    document.id = nextId++;
                    document.fileName =
                        entry.path().filename().string();

                    document.filePath =
                        fs::absolute(entry.path(), entryError).string();

                    if (entryError) {
                        document.filePath =
                            entry.path().string();
                    }

                    document.extension = extension;
                    document.content = content;

                    document.wordCount =
                        Tokenizer::tokenize(content).size();

                    documents.push_back(document);
                }
            }
        }

        it.increment(ec);
    }

    return documents;
}
