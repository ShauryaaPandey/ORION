#pragma once

#include "SearchResult.h"
#include <vector>
#include <cstddef>

class MaxHeap {
private:
    std::vector<SearchResult> heap;

    void heapifyUp(std::size_t index);
    void heapifyDown(std::size_t index);

public:
    void push(const SearchResult& result);
    SearchResult pop();

    bool empty() const;
    std::size_t size() const;
};