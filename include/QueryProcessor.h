#pragma once

#include "InvertedIndex.h"

#include <string>
#include <vector>

class QueryProcessor {
public:
    static std::vector<int> process(
        const std::string& query,
        const InvertedIndex& index);
};