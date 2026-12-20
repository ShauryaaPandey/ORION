
#include "TextExtractor.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <system_error>

namespace fs = std::filesystem;

static std::string quotePath(const std::string& path) {
#ifdef _WIN32
    return "\"" + path + "\"";
#else
    std::string result = "'";

    for (char c : path) {
        if (c == '\'') {
            result += "'\\''";
        } else {
            result += c;
        }
    }

    return result + "'";
#endif
}

static std::string readTextFile(const fs::path& path) {

    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        return "";
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();

    if (file.bad()) {
        return "";
    }

    return buffer.str();
}

std::string TextExtractor::extract(
    const std::string& filePath) {

    fs::path input(filePath);
    std::error_code ec;

    if (!fs::exists(input, ec) || ec ||
        !fs::is_regular_file(input, ec) || ec) {
        return "";
    }

    std::string ext = input.extension().string();

    std::transform(
        ext.begin(), ext.end(),
        ext.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    if (ext == ".txt" || ext == ".cpp" ||
        ext == ".h" || ext == ".hpp" ||
        ext == ".c" || ext == ".cc" ||
        ext == ".md") {

        return readTextFile(input);
    }

    const auto stamp =
        std::chrono::steady_clock::now()
            .time_since_epoch().count();

    fs::path tempDir =
        fs::temp_directory_path(ec) /
        ("orion_" + std::to_string(stamp));

    if (ec) {
        return "";
    }

    fs::create_directories(tempDir, ec);

    if (ec) {
        return "";
    }

    std::string output;

    fs::path absoluteInput = fs::absolute(input, ec);

    if (ec) {
        fs::remove_all(tempDir, ec);
        return "";
    }

    if (ext == ".pdf") {

        fs::path outputFile = tempDir / "extracted.txt";

        std::string command =
            "pdftotext -layout " +
            quotePath(absoluteInput.string()) + " " +
            quotePath(outputFile.string());

        int status = std::system(command.c_str());

        if (status == 0 &&
            fs::exists(outputFile, ec) && !ec) {

            output = readTextFile(outputFile);
        }
    }

    else if (ext == ".doc" || ext == ".docx") {

        std::string command =
            "soffice --headless --convert-to txt:Text --outdir " +
            quotePath(tempDir.string()) + " " +
            quotePath(absoluteInput.string());

        int status = std::system(command.c_str());

        fs::path convertedFile =
            tempDir / (input.stem().string() + ".txt");

        if (status == 0 &&
            fs::exists(convertedFile, ec) && !ec) {

            output = readTextFile(convertedFile);
        }
    }

    fs::remove_all(tempDir, ec);

    return output;
}
