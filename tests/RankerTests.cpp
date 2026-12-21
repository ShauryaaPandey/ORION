#include "Ranker.h"

#include <cassert>
#include <iostream>

int main() {
    Document first;
    first.id = 1;
    first.content = "graph graph graph";

    Document second;
    second.id = 2;
    second.content = "tree";

    std::vector<Document> documents = {first, second};

    InvertedIndex index;
    index.addDocument(first);
    index.addDocument(second);

    Ranker ranker(index, documents);

    double score =
        ranker.calculateScore("graph", first);

    assert(score > 0.0);

    double absentScore =
        ranker.calculateScore("tree", first);

    assert(absentScore == 0.0);

    std::cout << "Ranker tests passed.\n";
}