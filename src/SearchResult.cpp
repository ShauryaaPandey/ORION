#include "SearchResult.h"
#include "PhraseMatcher.h"
#include "Tokenizer.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <unordered_set>
#include <vector>

namespace {

bool isWordChar(char ch) {
    return std::isalnum(static_cast<unsigned char>(ch)) != 0;
}

std::string toUpperAscii(const std::string& text) {
    std::string upper = text;
    std::transform(
        upper.begin(),
        upper.end(),
        upper.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });
    return upper;
}

std::string collapseWhitespace(const std::string& text) {
    std::string result;
    result.reserve(text.size());

    bool inSpace = false;

    for (unsigned char ch : text) {
        if (std::isspace(ch)) {
            if (!result.empty()) {
                inSpace = true;
            }
        } else {
            if (inSpace) {
                result += ' ';
                inSpace = false;
            }
            result += static_cast<char>(ch);
        }
    }

    return result;
}

std::string trimSpaces(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }

    std::size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return text.substr(start, end - start);
}

std::vector<std::string> extractQueryTerms(const std::string& query) {
    std::istringstream stream(query);
    std::string rawToken;

    std::vector<std::string> rawTokens;
    bool hasNonOperator = false;

    while (stream >> rawToken) {
        std::string upper = toUpperAscii(rawToken);
        if (upper != "AND" && upper != "OR") {
            hasNonOperator = true;
        }
        rawTokens.push_back(rawToken);
    }

    std::vector<std::string> terms;
    std::unordered_set<std::string> seen;

    for (const auto& token : rawTokens) {
        std::string upper = toUpperAscii(token);
        if (hasNonOperator && (upper == "AND" || upper == "OR")) {
            continue;
        }

        std::vector<std::string> subTokens = Tokenizer::tokenize(token);
        for (const auto& sub : subTokens) {
            if (seen.insert(sub).second) {
                terms.push_back(sub);
            }
        }
    }

    return terms;
}

bool isWholeWordAt(
    const std::string& text,
    std::size_t pos,
    std::size_t length) {

    bool leftBoundary = (pos == 0) || !isWordChar(text[pos - 1]);
    std::size_t after = pos + length;
    bool rightBoundary = (after >= text.size()) || !isWordChar(text[after]);

    return leftBoundary && rightBoundary;
}

std::size_t findWholeWordMatch(
    const std::string& normalizedText,
    const std::string& term) {

    if (term.empty() || term.size() > normalizedText.size()) {
        return std::string::npos;
    }

    std::size_t searchPos = 0;
    while (searchPos <= normalizedText.size() - term.size()) {
        std::size_t found = normalizedText.find(term, searchPos);
        if (found == std::string::npos) {
            return std::string::npos;
        }

        if (isWholeWordAt(normalizedText, found, term.size())) {
            return found;
        }

        searchPos = found + 1;
    }

    return std::string::npos;
}

} // namespace

std::string SearchResult::generateSnippet(
    const std::string& content,
    const std::string& query,
    std::size_t maxLength) {

    if (content.empty() || maxLength == 0) {
        return "";
    }

    std::string cleaned = collapseWhitespace(content);
    if (cleaned.empty()) {
        return "";
    }

    if (cleaned.size() <= maxLength) {
        return cleaned;
    }

    std::size_t matchPos = 0;
    std::size_t matchLength = 0;
    bool foundMatch = false;

    std::string trimmedQuery = collapseWhitespace(query);

    // First try an exact phrase match using Developer 1's KMP PhraseMatcher.
    if (!trimmedQuery.empty()) {
        int phraseIndex = PhraseMatcher::search(cleaned, trimmedQuery);
        if (phraseIndex >= 0) {
            std::size_t candidatePos = static_cast<std::size_t>(phraseIndex);
            if (isWholeWordAt(cleaned, candidatePos, trimmedQuery.size())) {
                matchPos = candidatePos;
                matchLength = trimmedQuery.size();
                foundMatch = true;
            }
        }
    }

    // Otherwise, find the earliest whole-word match among unique query terms.
    if (!foundMatch) {
        std::string normalizedContent = Tokenizer::normalize(cleaned);
        std::vector<std::string> terms = extractQueryTerms(trimmedQuery);

        for (const auto& term : terms) {
            std::size_t pos = findWholeWordMatch(normalizedContent, term);
            if (pos != std::string::npos) {
                if (!foundMatch || pos < matchPos) {
                    matchPos = pos;
                    matchLength = term.size();
                    foundMatch = true;
                }
            }
        }
    }

    std::size_t contextBefore = maxLength / 3;
    std::size_t start = (matchPos > contextBefore)
                            ? (matchPos - contextBefore)
                            : 0;

    if (start + maxLength > cleaned.size()) {
        start = cleaned.size() - maxLength;
    }

    // Avoid cutting a word at the start boundary.
    if (start > 0 &&
        isWordChar(cleaned[start - 1]) &&
        isWordChar(cleaned[start])) {
        std::size_t adjustedStart = start;
        while (adjustedStart < matchPos && isWordChar(cleaned[adjustedStart])) {
            ++adjustedStart;
        }
        while (adjustedStart < matchPos &&
               std::isspace(static_cast<unsigned char>(cleaned[adjustedStart]))) {
            ++adjustedStart;
        }
        if (adjustedStart <= matchPos) {
            start = adjustedStart;
        }
    }

    std::size_t end = std::min(start + maxLength, cleaned.size());
    std::size_t matchEnd = std::min(matchPos + matchLength, cleaned.size());

    // Avoid cutting a word at the end boundary.
    if (end < cleaned.size() &&
        isWordChar(cleaned[end - 1]) &&
        isWordChar(cleaned[end])) {
        std::size_t adjustedEnd = end;
        while (adjustedEnd > start && isWordChar(cleaned[adjustedEnd - 1])) {
            --adjustedEnd;
        }
        while (adjustedEnd > start &&
               std::isspace(static_cast<unsigned char>(cleaned[adjustedEnd - 1]))) {
            --adjustedEnd;
        }
        if (adjustedEnd > start && adjustedEnd >= matchEnd) {
            end = adjustedEnd;
        }
    }

    std::string snippet = trimSpaces(cleaned.substr(start, end - start));
    if (snippet.empty()) {
        snippet = trimSpaces(cleaned.substr(0, maxLength));
    }

    bool truncatedStart = start > 0;
    bool truncatedEnd = end < cleaned.size();

    if (truncatedStart) {
        snippet = "..." + snippet;
    }
    if (truncatedEnd) {
        snippet += "...";
    }

    return snippet;
}

