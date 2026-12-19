#include "QueryProcessor.h"
#include "Tokenizer.h"

#include <algorithm>
#include <sstream>

static std::vector<int> intersection(
    const std::vector<int>& a,
    const std::vector<int>& b) {

    std::vector<int> result;

    for (int id : a) {
        if (std::find(b.begin(), b.end(), id) != b.end()) {
            result.push_back(id);
        }
    }

    return result;
}

static std::vector<int> unionLists(
    const std::vector<int>& a,
    const std::vector<int>& b) {

    std::vector<int> result = a;

    for (int id : b) {
        if (std::find(result.begin(), result.end(), id) ==
            result.end()) {
            result.push_back(id);
        }
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::vector<int> QueryProcessor::process(
    const std::string& query,
    const InvertedIndex& index) {

    std::istringstream stream(query);
    std::string token;

    std::vector<int> result;
    bool firstTerm = true;
    bool useOr = false;
    bool pendingOperator = false;

    while (stream >> token) {
        std::string upper = token;

        std::transform(
            upper.begin(), upper.end(),
            upper.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::toupper(c));
            });

        if (upper == "AND") {
            useOr = false;
            pendingOperator = true;
            continue;
        }

        if (upper == "OR") {
            useOr = true;
            pendingOperator = true;
            continue;
        }

        std::vector<int> current =
            index.searchWord(token);

        if (firstTerm) {
            result = current;
            firstTerm = false;
        } else if (useOr) {
            result = unionLists(result, current);
        } else {
            result = intersection(result, current);
        }

        pendingOperator = false;
    }

    if (firstTerm || pendingOperator) {
        return {};
    }

    return result;
}