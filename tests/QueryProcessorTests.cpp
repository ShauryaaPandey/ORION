#include "QueryProcessor.h"

#include <cassert>
#include <iostream>

int main() {
    Document first;
    first.id = 1;
    first.content = "graph dijkstra";

    Document second;
    second.id = 2;
    second.content = "graph tree";

    InvertedIndex index;
    index.addDocument(first);
    index.addDocument(second);

    auto andResult =
        QueryProcessor::process("graph AND dijkstra", index);

    assert(andResult.size() == 1);
    assert(andResult[0] == 1);

    auto orResult =
        QueryProcessor::process("dijkstra OR tree", index);

    assert(orResult.size() == 2);

    std::cout << "QueryProcessor tests passed.\n";
}