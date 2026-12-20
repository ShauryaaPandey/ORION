#include "SearchEngine.h"

#include <iostream>
#include <string>
#include <vector>

static void printUsage() {
    std::cout
        << "\nORION - Local Document Search Engine\n\n"
        << "Usage:\n"
        << "  orion <directory> word <query>\n"
        << "  orion <directory> sentence <phrase>\n"
        << "  orion <directory> file <query> <topK>\n\n"
        << "Examples:\n"
        << "  orion ./samples word dijkstra\n"
        << "  orion ./samples word \"graph AND dijkstra\"\n"
        << "  orion ./samples sentence \"Dijkstra finds shortest paths\"\n"
        << "  orion ./samples file \"graph algorithms\" 5\n\n";
}

static void displayResults(
    const std::vector<SearchResult>& results) {

    if (results.empty()) {
        std::cout << "\nNo matching documents found.\n";
        return;
    }

    int rank = 1;

    for (const auto& result : results) {
        std::cout << "\n[" << rank++ << "] "
                  << result.fileName << "\n";

        std::cout << "Path: " << result.filePath << "\n";

        std::cout << "Score: " << result.score << "\n";

        std::cout << "Snippet: "
                  << result.snippet << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        printUsage();
        return 1;
    }

    std::string directory = argv[1];
    std::string mode = argv[2];

    SearchEngine engine;

    std::cout << "Indexing documents...\n";

    if (!engine.indexDirectory(directory)) {
        std::cout << "No supported documents found or directory is invalid.\n";
        return 1;
    }

    std::cout << "Indexed "
              << engine.getDocumentCount()
              << " documents.\n";

    if (mode == "word") {
        std::string query = argv[3];

        for (int i = 4; i < argc; ++i) {
            query += " ";
            query += argv[i];
        }

        displayResults(engine.searchWord(query));
    }
    else if (mode == "sentence") {
        std::string query = argv[3];

        for (int i = 4; i < argc; ++i) {
            query += " ";
            query += argv[i];
        }

        displayResults(engine.searchSentence(query));
    }
    else if (mode == "file") {
        if (argc < 5) {
            printUsage();
            return 1;
        }

        std::string query = argv[3];
        int topK = 0;

        try {
            topK = std::stoi(argv[argc - 1]);
        } catch (...) {
            std::cerr << "Invalid Top-K value.\n";
            return 1;
        }

        for (int i = 4; i < argc - 1; ++i) {
            query += " ";
            query += argv[i];
        }

        displayResults(engine.searchFile(query, topK));
    }
    else {
        printUsage();
        return 1;
    }

    return 0;
}