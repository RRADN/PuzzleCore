#pragma once

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>

namespace puzzletecore {

// Reads a whole file as text. Returns false and fills `error` when the file
// cannot be opened or read.
inline bool readTextFile(const std::string& path, std::string* out, std::string* error) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        if (error) *error = "Cannot open file: " + path;
        return false;
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();

    if (!input.good() && !input.eof()) {
        if (error) *error = "Cannot read file: " + path;
        return false;
    }

    if (out) *out = buffer.str();
    return true;
}

// Writes a file through a temporary path and renames it, so an interrupted
// write never leaves a half-written profile/history behind.
inline bool writeTextFileAtomic(const std::string& path, const std::string& content, std::string* error) {
    const std::string temporary = path + ".tmp";

    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        if (!output) {
            if (error) *error = "Cannot create file: " + temporary;
            return false;
        }
        output << content;
        output.flush();
        if (!output) {
            if (error) *error = "Cannot write file: " + temporary;
            std::error_code ignored;
            std::filesystem::remove(temporary, ignored);
            return false;
        }
    }

    std::error_code ec;
    std::filesystem::rename(temporary, path, ec);
    if (ec) {
        // Windows refuses to rename over an existing file.
        std::error_code ignored;
        std::filesystem::remove(path, ignored);
        ec.clear();
        std::filesystem::rename(temporary, path, ec);
        if (ec) {
            if (error) *error = "Cannot replace file: " + path;
            std::error_code ignored;
            std::filesystem::remove(temporary, ignored);
            return false;
        }
    }

    return true;
}

inline bool renameFile(const std::string& from, const std::string& to) {
    std::error_code ec;
    std::filesystem::rename(from, to, ec);
    return !ec;
}

inline bool pathExists(const std::string& path) {
    std::error_code ec;
    return std::filesystem::exists(path, ec);
}

} // namespace puzzletecore