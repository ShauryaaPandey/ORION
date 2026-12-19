#include "PhraseMatcher.h"
#include "Tokenizer.h"

#include <vector>

int PhraseMatcher::search(
    const std::string& text,
    const std::string& pattern) {

    std::string source = Tokenizer::normalize(text);
    std::string target = Tokenizer::normalize(pattern);

    if (target.empty()) {
        return -1;
    }

    std::vector<int> lps(target.size(), 0);

    for (std::size_t i = 1, len = 0; i < target.size();) {
        if (target[i] == target[len]) {
            lps[i++] = static_cast<int>(++len);
        } else if (len > 0) {
            len = static_cast<std::size_t>(lps[len - 1]);
        } else {
            lps[i++] = 0;
        }
    }

    std::size_t i = 0;
    std::size_t j = 0;

    while (i < source.size()) {
        if (source[i] == target[j]) {
            ++i;
            ++j;

            if (j == target.size()) {
                return static_cast<int>(i - j);
            }
        } else if (j > 0) {
            j = static_cast<std::size_t>(lps[j - 1]);
        } else {
            ++i;
        }
    }

    return -1;
}