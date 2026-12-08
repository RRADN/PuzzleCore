#pragma once

#include <string>
#include <vector>

namespace puzzletecore {

std::vector<std::string> split(const std::string& text, char delimiter);

// Strict non-negative integer parser: only ASCII digits, no sign, no spaces.
// Rejects empty strings, trailing characters and overflow.
bool parseInt(const std::string& text, int* out);

bool parseInt64(const std::string& text, long long* out);

std::string trim(const std::string& text);

std::string toLower(std::string text);

bool isAsciiAlphanumeric(const std::string& text);

std::string join(const std::vector<std::string>& parts, const std::string& delimiter);

} // namespace puzzletecore