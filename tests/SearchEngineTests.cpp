#include "SearchEngine.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

int main() {
    namespace fs = std::filesystem;

    fs::path folder =
        fs::temp_directory_path() / "orion_engine_test";

    fs::create_directories(folder);

    {
        std::ofstream file(folder / "graph.txt");
        file << "Dijkstra finds shortest paths in a graph.";
    }

    SearchEngine engine;

    assert(engine.indexDirectory(folder.string()));
    assert(engine.getDocumentCount() == 1);

    auto wordResults = engine.searchWord("dijkstra");
    assert(wordResults.size() == 1);

    auto phraseResults =
        engine.searchSentence("shortest paths");

    assert(phraseResults.size() == 1);

    auto rankedResults =
        engine.searchFile("graph shortest", 5);

    assert(rankedResults.size() == 1);

    fs::remove_all(folder);

    std::cout << "SearchEngine tests passed.\n";
}