#include "PhraseMatcher.h"

#include <cassert>
#include <iostream>

int main() {
    assert(PhraseMatcher::search(
        "Dijkstra finds shortest paths",
        "shortest paths") >= 0);

    assert(PhraseMatcher::search(
        "Dijkstra finds shortest paths",
        "longest paths") == -1);

    std::cout << "PhraseMatcher tests passed.\n";
}