#include "util/textUtils.hpp"

#include <cctype>
#include <cstdint>
#include <climits>
#include <cstddef>
#include <string>
#include <vector>

namespace puzzletecore {

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::string current;

    for (char character : text) {
        if (character == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current += character;
        }
    }

    parts.push_back(current);
    return parts;
}

bool parseInt(const std::string& text, int* out) {
    if (text.empty()) {
        return false;
    }

    long long value = 0;
    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }
        value = value * 10 + (character - '0');
        if (value > INT32_MAX) {
            return false;
        }
    }

    if (out) {
        *out = static_cast<int>(value);
    }
    return true;
}

bool parseInt64(const std::string& text, long long* out) {
    if (text.empty()) {
        return false;
    }

    long long value = 0;
    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }
        const int digit = character - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }

    if (out) {
        *out = value;
    }
    return true;
}

std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }

    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return text.substr(start, end - start);
}

std::string toLower(std::string text) {
    for (char& character : text) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character - 'A' + 'a');
        }
    }
    return text;
}

bool isAsciiAlphanumeric(const std::string& text) {
    for (char character : text) {
        const bool isDigit = character >= '0' && character <= '9';
        const bool isUpper = character >= 'A' && character <= 'Z';
        const bool isLower = character >= 'a' && character <= 'z';
        if (!isDigit && !isUpper && !isLower) {
            return false;
        }
    }
    return true;
}

std::string join(const std::vector<std::string>& parts, const std::string& delimiter) {
    std::string result;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) {
            result += delimiter;
        }
        result += parts[i];
    }
    return result;
}

} // namespace puzzletecore