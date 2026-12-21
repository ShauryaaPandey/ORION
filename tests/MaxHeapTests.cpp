#include "MaxHeap.h"

#include <cassert>
#include <iostream>

int main() {
    MaxHeap heap;

    SearchResult first;
    first.score = 2.0;

    SearchResult second;
    second.score = 5.0;

    SearchResult third;
    third.score = 3.0;

    heap.push(first);
    heap.push(second);
    heap.push(third);

    assert(heap.size() == 3);
    assert(heap.pop().score == 5.0);
    assert(heap.pop().score == 3.0);
    assert(heap.pop().score == 2.0);
    assert(heap.empty());

    std::cout << "MaxHeap tests passed.\n";
}