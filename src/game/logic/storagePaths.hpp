#pragma once

#include <string>

namespace puzzletecore {

// Filesystem layout for the local data (profiles, history, settings).
//
// The root is expected to end with a separator; Game builds it from
// SDL_GetBasePath() + "data/". Tests pass a temporary folder.
class StoragePaths {
public:
    explicit StoragePaths(std::string root);

    const std::string& root() const;

    std::string profilesDir() const;
    std::string historyDir() const;
    std::string profileFile(const std::string& name) const;
    std::string historyFile(const std::string& name) const;
    std::string settingsFile() const;

    void ensureDirectories() const;

private:
    std::string root_;
};

} // namespace puzzletecore