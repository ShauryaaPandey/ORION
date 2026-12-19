#pragma once

#include <string>

class PhraseMatcher {
public:
    static int search(
        const std::string& text,
        const std::string& pattern);
};