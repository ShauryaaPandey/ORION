#include "InvertedIndex.h"

#include <cassert>
#include <iostream>

int main() {
    Document first;
    first.id = 1;
    first.content = "graph algorithms graph";

    Document second;
    second.id = 2;
    second.content = "tree algorithms";

    InvertedIndex index;
    index.addDocument(first);
    index.addDocument(second);

    auto graphResults = index.searchWord("graph");
    auto treeResults = index.searchWord("tree");

    assert(graphResults.size() == 1);
    assert(graphResults[0] == 1);

    assert(treeResults.size() == 1);
    assert(treeResults[0] == 2);

    const auto* postings = index.getPostings("graph");

    assert(postings != nullptr);
    assert(postings->at(1).size() == 2);

    std::cout << "InvertedIndex tests passed.\n";
}