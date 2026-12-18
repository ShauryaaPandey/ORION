#include "Tokenizer.h"

#include <cctype>

std::string Tokenizer::normalize(const std::string& text) {
    std::string result;

    for (unsigned char ch : text) {
        result += static_cast<char>(std::tolower(ch));
    }

    return result;
}

std::vector<std::string> Tokenizer::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string current;

    for (unsigned char ch : text) {
        if (std::isalnum(ch)) {
            current += static_cast<char>(std::tolower(ch));
        } else if (!current.empty()) {
            tokens.push_back(current);
            current.clear();
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}