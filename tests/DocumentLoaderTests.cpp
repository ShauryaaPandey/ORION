#include "DocumentLoader.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

int main() {
    namespace fs = std::filesystem;

    fs::path folder = fs::temp_directory_path() / "orion_loader_test";
    fs::create_directories(folder);

    {
        std::ofstream file(folder / "test.txt");
        file << "Hello ORION";
    }

    DocumentLoader loader;
    auto documents = loader.loadDirectory(folder.string());

    assert(documents.size() == 1);
    assert(documents[0].fileName == "test.txt");
    assert(documents[0].content == "Hello ORION");

    fs::remove_all(folder);

    std::cout << "DocumentLoader tests passed.\n";
}