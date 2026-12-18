#pragma once

#include <string>
#include <cstddef>

struct Document {
    int id = 0;
    std::string fileName;
    std::string filePath;
    std::string extension;
    std::string content;
    std::size_t wordCount = 0;
};