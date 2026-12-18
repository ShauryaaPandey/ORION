#pragma once

#include <string>
#include <vector>

class Tokenizer {
public:
    static std::string normalize(const std::string& text);
    static std::vector<std::string> tokenize(const std::string& text);
};