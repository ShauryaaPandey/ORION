#include "TextExtractor.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <algorithm>
#include <chrono>

namespace fs = std::filesystem;

static std::string quotePath(const std::string& path) {
#ifdef _WIN32
    return "\"" + path + "\"";
#else
    std::string result = "'";
    for (char c : path) {
        if (c == '\'') result += "'\\''";
        else result += c;
    }
    return result + "'";
#endif
}

static std::string readTextFile(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        return "";
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string TextExtractor::extract(const std::string& filePath) {
    fs::path input(filePath);

    if (!fs::exists(input) || !fs::is_regular_file(input)) {
        return "";
    }

    std::string ext = input.extension().string();

    std::transform(ext.begin(), ext.end(), ext.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

    if (ext == ".txt" || ext == ".cpp" || ext == ".h" ||
        ext == ".hpp" || ext == ".c" || ext == ".cc" ||
        ext == ".md") {
        return readTextFile(input);
    }

    const auto stamp =
        std::chrono::steady_clock::now().time_since_epoch().count();

    fs::path tempDir =
        fs::temp_directory_path() /
        ("orion_" + std::to_string(stamp));

    std::error_code ec;
    fs::create_directories(tempDir, ec);

    if (ec) {
        return "";
    }

    std::string output;

    if (ext == ".pdf") {
        fs::path outputFile = tempDir / "extracted.txt";

        std::string command =
            "pdftotext -layout " +
            quotePath(fs::absolute(input).string()) + " " +
            quotePath(outputFile.string());

        if (std::system(command.c_str()) == 0) {
            output = readTextFile(outputFile);
        }
    } else if (ext == ".doc" || ext == ".docx") {
        std::string command =
            "soffice --headless --convert-to txt:Text --outdir " +
            quotePath(tempDir.string()) + " " +
            quotePath(fs::absolute(input).string());

        if (std::system(command.c_str()) == 0) {
            fs::path converted =
                tempDir / (input.stem().string() + ".txt");

            output = readTextFile(converted);
        }
    }

    fs::remove_all(tempDir, ec);
    return output;
}