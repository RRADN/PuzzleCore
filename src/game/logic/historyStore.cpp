#include "historyStore.hpp"

#include "util/fileUtils.hpp"
#include "levelCatalog.hpp"
#include "starRating.hpp"
#include "util/textUtils.hpp"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <unordered_set>
#include <utility>

namespace puzzletecore {

namespace {

std::string checksumHex(const std::string& payload) {
    std::uint64_t hash = 1469598103934665603ULL;
    for (unsigned char character : payload) {
        hash ^= character;
        hash *= 1099511628211ULL;
    }

    std::ostringstream out;
    out << std::hex << std::setw(16) << std::setfill('0') << hash;
    return out.str();
}

} // namespace

HistoryStore::HistoryStore(const StoragePaths& paths, int maxLevel)
    : paths_(paths), maxLevel_(maxLevel) {}

HistoryStore::LoadResult HistoryStore::readFile(const std::string& name) {
    LoadResult result;
    result.data.name = name;

    const std::string path = paths_.historyFile(name);
    std::string content;
    if (!pathExists(path)) {
        result.ok = true;
        return result;
    }

    if (!readTextFile(path, &content, &result.message)) {
        result.ok = false;
        result.corrupt = true;
        result.message = "Cannot read history file: " + result.message;
        return result;
    }

    std::string payload;
    if (!splitChecksum(content, &payload, &result.message)) {
        result.ok = false;
        result.corrupt = true;
        return result;
    }

    if (!parse(payload, name, &result.data, &result.message)) {
        result.ok = false;
        result.corrupt = true;
        return result;
    }

    result.ok = true;
    return result;
}

HistoryStore::LoadResult HistoryStore::load(const std::string& name) {
    LoadResult result = readFile(name);

    currentName_ = name;
    loaded_ = true;

    if (result.ok) {
        corrupt_ = false;
        corruptionMessage_.clear();
        data_ = result.data;
    } else {
        corrupt_ = true;
        corruptionMessage_ = result.message;
        data_ = Data{};
        data_.name = name;
    }

    return result;
}

bool HistoryStore::saveCurrent(std::string* error) {
    if (!loaded_ || currentName_.empty()) {
        if (error) *error = "History is not loaded";
        return false;
    }

    if (corrupt_) {
        // Preserve the unreadable file before replacing it.
        const std::string path = paths_.historyFile(currentName_);
        std::error_code ignored;
        std::filesystem::rename(path, path + ".corrupt", ignored);
        corrupt_ = false;
        corruptionMessage_.clear();
    }

    return writeFile(currentName_, data_, error);
}

bool HistoryStore::recordCompletion(int level,
                                   int moves,
                                   int minMoves,
                                   std::string* error) {
    if (!loaded_ || currentName_.empty()) {
        if (error) *error = "History is not loaded";
        return false;
    }
    if (level < 1 || level > maxLevel_) {
        if (error) *error = "Invalid level for this history";
        return false;
    }
    if (moves < 0) {
        if (error) *error = "Moves cannot be negative";
        return false;
    }
    if (minMoves <= 0) {
        if (error) *error = "Invalid minimum moves";
        return false;
    }

    const int stars = StarRating::calculate(moves, minMoves);
    auto it = std::find_if(data_.entries.begin(), data_.entries.end(),
                          [level](const HistoryEntry& entry) { return entry.level == level; });

    if (it == data_.entries.end()) {
        data_.entries.push_back(HistoryEntry{level, moves, stars});
    } else if (moves < it->moves) {
        it->moves = moves;
        it->stars = stars;
    }

    std::sort(data_.entries.begin(), data_.entries.end(),
              [](const HistoryEntry& a, const HistoryEntry& b) { return a.level < b.level; });

    data_.hasSave = false;
    return saveCurrent(error);
}

bool HistoryStore::setSave(const SaveGame& save, std::string* error) {
    if (!loaded_ || currentName_.empty()) {
        if (error) *error = "History is not loaded";
        return false;
    }
    if (!validateSave(save, error)) {
        return false;
    }

    data_.save = save;
    data_.hasSave = true;
    return saveCurrent(error);
}

bool HistoryStore::clearSave(std::string* error) {
    if (!loaded_ || currentName_.empty()) {
        if (error) *error = "History is not loaded";
        return false;
    }

    data_.hasSave = false;
    data_.save = SaveGame{};
    return saveCurrent(error);
}

const HistoryStore::Data& HistoryStore::data() const {
    return data_;
}

bool HistoryStore::isCorrupt() const {
    return corrupt_;
}

const std::string& HistoryStore::corruptionMessage() const {
    return corruptionMessage_;
}

const HistoryEntry* HistoryStore::entryFor(int level) const {
    for (const HistoryEntry& entry : data_.entries) {
        if (entry.level == level) {
            return &entry;
        }
    }
    return nullptr;
}

bool HistoryStore::validateSave(const SaveGame& save, std::string* error) const {
    const Level* level = LevelCatalog::instance().find(save.level());
    if (level == nullptr) {
        if (error) *error = "Save references an unknown level";
        return false;
    }
    if (save.bottles().size() != static_cast<std::size_t>(level->bottleCount())) {
        if (error) *error = "Save has an invalid bottle count";
        return false;
    }
    for (const auto& bottle : save.bottles()) {
        if (bottle.size() > static_cast<std::size_t>(level->capacity())) {
            if (error) *error = "Save bottle exceeds capacity";
            return false;
        }
    }
    return true;
}

bool HistoryStore::writeFile(const std::string& name, const Data& data, std::string* error) const {
    std::vector<std::string> lines;
    lines.push_back("PUZZLE_CORE_HISTORY 1");
    lines.push_back("name=" + data.name);
    lines.push_back("entries=" + std::to_string(data.entries.size()));

    for (const HistoryEntry& entry : data.entries) {
        lines.push_back("LEVEL " + std::to_string(entry.level) + " " +
                        std::to_string(entry.moves) + " " +
                        std::to_string(entry.stars));
    }

    if (data.hasSave) {
        lines.push_back("SAVE " + data.save.encode());
    }

    const std::string payload = join(lines, "\n") + "\n";
    const std::string content = payload + "CHECKSUM " + checksumHex(payload) + "\n";
    return writeTextFileAtomic(paths_.historyFile(name), content, error);
}

std::string HistoryStore::checksum(const std::string& payload) {
    return checksumHex(payload);
}

bool HistoryStore::splitChecksum(const std::string& content,
                                std::string* payload,
                                std::string* error) {
    std::string body = content;
    if (!body.empty() && body.back() == '\n') {
        body.pop_back();
    }

    const std::size_t newline = body.find_last_of('\n');
    const std::string lastLine =
        (newline == std::string::npos) ? body : body.substr(newline + 1);

    if (lastLine.rfind("CHECKSUM ", 0) != 0) {
        if (error) *error = "History file is missing its checksum";
        return false;
    }

    const std::string stored = toLower(lastLine.substr(9));
    if (stored.size() != 16) {
        if (error) *error = "History checksum is malformed";
        return false;
    }

    const std::string payloadText =
        (newline == std::string::npos) ? std::string() : body.substr(0, newline + 1);

    if (checksum(payloadText) != stored) {
        if (error) *error = "History checksum mismatch (file may be corrupt)";
        return false;
    }

    *payload = payloadText;
    return true;
}

bool HistoryStore::parse(const std::string& payload,
                         const std::string& name,
                         Data* out,
                         std::string* error) {
    std::vector<std::string> lines = split(payload, '\n');
    if (!lines.empty() && lines.back().empty()) {
        lines.pop_back();
    }

    if (lines.size() < 3 || lines[0] != "PUZZLE_CORE_HISTORY 1") {
        if (error) *error = "History file has an invalid header or is incomplete";
        return false;
    }

    if (lines[1].rfind("name=", 0) != 0 || lines[1].substr(5) != name) {
        if (error) *error = "History file does not belong to this profile";
        return false;
    }

    if (lines[2].rfind("entries=", 0) != 0) {
        if (error) *error = "History file has an invalid entry count";
        return false;
    }

    int entries = 0;
    if (!parseInt(lines[2].substr(8), &entries) || entries < 0) {
        if (error) *error = "History file has an invalid entry count";
        return false;
    }

    Data parsed;
    parsed.name = name;

    std::unordered_set<int> levels;
    std::size_t index = 3;
    for (int i = 0; i < entries; ++i) {
        if (index >= lines.size() || lines[index].rfind("LEVEL ", 0) != 0) {
            if (error) *error = "History file is incomplete or has an invalid entry";
            return false;
        }

        const std::vector<std::string> fields =
            split(lines[index].substr(6), ' ');
        if (fields.size() != 3) {
            if (error) *error = "History file has an invalid entry";
            return false;
        }

        int level = 0;
        int moves = 0;
        int stars = 0;
        if (!parseInt(fields[0], &level) || !parseInt(fields[1], &moves) ||
            !parseInt(fields[2], &stars)) {
            if (error) *error = "History file has an invalid entry";
            return false;
        }
        if (level < 1 || level > maxLevel_ || stars < 1 || stars > 3) {
            if (error) *error = "History file has an invalid level or star count";
            return false;
        }
        if (!levels.insert(level).second) {
            if (error) *error = "History file has duplicate levels";
            return false;
        }

        parsed.entries.push_back(HistoryEntry{level, moves, stars});
        ++index;
    }

    if (index < lines.size()) {
        if (lines[index].rfind("SAVE ", 0) != 0) {
            if (error) *error = "History file contains unexpected data";
            return false;
        }
        SaveGame save;
        if (!SaveGame::decode(lines[index].substr(5), &save, error) ||
            !validateSave(save, error)) {
            return false;
        }
        parsed.save = std::move(save);
        parsed.hasSave = true;
        ++index;
    }

    if (index != lines.size()) {
        if (error) *error = "History file contains unexpected data";
        return false;
    }

    *out = std::move(parsed);
    return true;
}

} // namespace puzzletecore