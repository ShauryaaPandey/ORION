#include "MaxHeap.h"

#include <stdexcept>
#include <utility>

void MaxHeap::heapifyUp(std::size_t index) {
    while (index > 0) {
        std::size_t parent = (index - 1) / 2;

        if (heap[parent].score >= heap[index].score) {
            break;
        }

        std::swap(heap[parent], heap[index]);
        index = parent;
    }
}

void MaxHeap::heapifyDown(std::size_t index) {
    std::size_t n = heap.size();

    while (true) {
        std::size_t largest = index;
        std::size_t left = 2 * index + 1;
        std::size_t right = 2 * index + 2;

        if (left < n && heap[left].score > heap[largest].score) {
            largest = left;
        }

        if (right < n && heap[right].score > heap[largest].score) {
            largest = right;
        }

        if (largest == index) {
            break;
        }

        std::swap(heap[index], heap[largest]);
        index = largest;
    }
}

void MaxHeap::push(const SearchResult& result) {
    heap.push_back(result);
    heapifyUp(heap.size() - 1);
}

SearchResult MaxHeap::pop() {
    if (heap.empty()) {
        throw std::runtime_error("Cannot pop from an empty heap");
    }

    SearchResult result = heap.front();

    heap.front() = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapifyDown(0);
    }

    return result;
}

bool MaxHeap::empty() const {
    return heap.empty();
}

std::size_t MaxHeap::size() const {
    return heap.size();
}