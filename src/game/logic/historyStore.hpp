#pragma once

#include <string>
#include <vector>

#include "historyEntry.hpp"
#include "saveGame.hpp"
#include "storagePaths.hpp"

namespace puzzletecore {

// Completion history and in-progress save of one profile.
//
// The file is line based, versioned and protected by a checksum, and it is
// validated strictly when loaded (RQNF20, RQNF24). A corrupted file is
// reported, never silently accepted, and is backed up before the next save.
class HistoryStore {
public:
    struct Data {
        std::string name;
        std::vector<HistoryEntry> entries;
        bool hasSave = false;
        SaveGame save;
    };

    struct LoadResult {
        bool ok = false;
        bool corrupt = false;
        std::string message;
        Data data;
    };

    HistoryStore(const StoragePaths& paths, int maxLevel);

    // Loads (or creates an empty in-memory history) for `name`.
    LoadResult load(const std::string& name);

    bool saveCurrent(std::string* error);
    bool recordCompletion(int level, int moves, int minMoves, std::string* error);
    bool setSave(const SaveGame& save, std::string* error);
    bool clearSave(std::string* error);

    const Data& data() const;
    bool isCorrupt() const;
    const std::string& corruptionMessage() const;
    const HistoryEntry* entryFor(int level) const;

private:
    StoragePaths paths_;
    int maxLevel_ = 0;
    Data data_{};
    std::string currentName_;
    bool loaded_ = false;
    bool corrupt_ = false;
    std::string corruptionMessage_;

    LoadResult readFile(const std::string& name);
    bool writeFile(const std::string& name, const Data& data, std::string* error) const;
    bool validateSave(const SaveGame& save, std::string* error) const;

    static std::string checksum(const std::string& payload);
    static bool splitChecksum(const std::string& content,
                              std::string* payload,
                              std::string* error);
    bool parse(const std::string& payload,
                      const std::string& name,
                      Data* out,
                      std::string* error);
};

} // namespace puzzletecore