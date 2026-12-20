
#include "QueryProcessor.h"
#include "Tokenizer.h"

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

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
        if (std::find(result.begin(), result.end(), id)
            == result.end()) {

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

    std::vector<int> finalResult;
    std::vector<int> currentAndGroup;

    bool firstTermInGroup = true;
    bool expectingTerm = true;
    bool hasTerm = false;

    while (stream >> token) {

        std::string upper = token;

        std::transform(
            upper.begin(), upper.end(),
            upper.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::toupper(c));
            }
        );

        if (upper == "AND") {

            if (expectingTerm || firstTermInGroup) {
                return {};
            }

            expectingTerm = true;
            continue;
        }

        if (upper == "OR") {

            if (expectingTerm || firstTermInGroup) {
                return {};
            }

            finalResult = unionLists(
                finalResult,
                currentAndGroup
            );

            currentAndGroup.clear();

            firstTermInGroup = true;
            expectingTerm = true;

            continue;
        }

        if (!expectingTerm) {
            return {};
        }

        std::vector<int> current =
            index.searchWord(token);

        if (firstTermInGroup) {

            currentAndGroup = current;
            firstTermInGroup = false;

        } else {

            currentAndGroup = intersection(
                currentAndGroup,
                current
            );
        }

        expectingTerm = false;
        hasTerm = true;
    }

    if (!hasTerm || expectingTerm) {
        return {};
    }

    finalResult = unionLists(
        finalResult,
        currentAndGroup
    );

    return finalResult;
}
