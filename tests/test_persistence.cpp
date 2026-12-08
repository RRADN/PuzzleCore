#include "test_framework.hpp"

#include "game/logic/historyStore.hpp"
#include "game/logic/levelCatalog.hpp"
#include "game/logic/profileStore.hpp"
#include "game/logic/saveGame.hpp"
#include "game/logic/storagePaths.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using puzzletecore::HistoryStore;
using puzzletecore::LevelCatalog;
using puzzletecore::Profile;
using puzzletecore::ProfileStore;
using puzzletecore::SaveGame;
using puzzletecore::StoragePaths;

namespace fs = std::filesystem;

int tempCounter = 0;

fs::path makeTempDir(const std::string& name) {
    const auto unique = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path dir = fs::temp_directory_path() /
                         ("puzzlecore_test_" + name + "_" + std::to_string(unique) + "_" +
                          std::to_string(tempCounter++));
    fs::create_directories(dir);
    return dir;
}

std::string readFile(const fs::path& path) {
    std::ifstream input(path);
    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

void writeFile(const fs::path& path, const std::string& content) {
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output << content;
}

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

std::string checkedFile(const std::string& payload) {
    return payload + "CHECKSUM " + checksumHex(payload) + "\n";
}

std::string historyPayload(const std::string& name,
                           const std::vector<std::string>& entries,
                           const std::string& extra = "") {
    std::string payload = "PUZZLE_CORE_HISTORY 1\n";
    payload += "name=" + name + "\n";
    payload += "entries=" + std::to_string(entries.size()) + "\n";
    for (const std::string& entry : entries) {
        payload += entry + "\n";
    }
    payload += extra;
    if (!extra.empty() && extra.back() != '\n') {
        payload += "\n";
    }
    return payload;
}

void testProfileValidation() {
    std::string error;
    CHECK(ProfileStore::isValidName("Ada", &error));
    CHECK(error.empty());
    CHECK(ProfileStore::isValidName("abc123", &error));
    CHECK(ProfileStore::isValidName(std::string(19, 'a'), &error));
    CHECK(ProfileStore::isValidName("", &error) == false);
    CHECK(error.find("empty") != std::string::npos);

    CHECK(ProfileStore::isValidName("ab", &error) == false);
    CHECK(error.find("3 and 20") != std::string::npos);

    CHECK(ProfileStore::isValidName("ab cd", &error) == false);
    CHECK(ProfileStore::isValidName("café", &error) == false);
    CHECK(ProfileStore::isValidName("ad-rian", &error) == false);
    CHECK(ProfileStore::isValidName(std::string(21, 'a'), &error) == false);
}

void testProfileRegistrationAndPersistence() {
    const fs::path dir = makeTempDir("profiles");
    const StoragePaths paths{(dir / "data").string()};
    paths.ensureDirectories();
    ProfileStore store(paths);

    Profile profile;
    std::string error;
    CHECK(store.registerProfile("Ada", &profile, &error));
    CHECK(error.empty());
    CHECK_EQ(profile.name(), std::string("Ada"));
    CHECK_EQ(profile.lastLevel(), 1);
    CHECK(fs::exists(paths.profileFile("Ada")));

    Profile loaded;
    CHECK(store.load("Ada", &loaded, &error));
    CHECK_EQ(loaded.name(), std::string("Ada"));
    CHECK_EQ(loaded.createdAt(), profile.createdAt());
    CHECK_EQ(loaded.lastLevel(), 1);

    CHECK(!store.registerProfile("Ada", &profile, &error));
    CHECK(error.find("already taken") != std::string::npos);

    CHECK(!store.registerProfile("a", &profile, &error));
    CHECK(error.find("3 and 20") != std::string::npos);

    CHECK(store.saveLast("Ada", &error));
    Profile savedProfile;
    CHECK(store.loadLast(&savedProfile, &error));
    CHECK_EQ(savedProfile.name(), std::string("Ada"));

    loaded.setLastLevel(4);
    CHECK(store.save(loaded, &error));
    CHECK(store.load("Ada", &loaded, &error));
    CHECK_EQ(loaded.lastLevel(), 4);

    std::vector<std::string> names;
    CHECK(store.list(&names));
    CHECK_EQ(names.size(), std::size_t{1});
    CHECK_EQ(names[0], std::string("Ada"));

    // Corrupt profile file: must be reported, not silently accepted.
    writeFile(paths.profileFile("Ada"), "garbage\n");
    CHECK(!store.load("Ada", &loaded, &error));
    CHECK(error.find("invalid") != std::string::npos);

    fs::remove_all(dir);
}

void testHistoryRoundTrip() {
    const fs::path dir = makeTempDir("history");
    const StoragePaths paths{(dir / "data").string()};
    paths.ensureDirectories();
    HistoryStore store(paths, LevelCatalog::instance().size());

    HistoryStore::LoadResult first = store.load("Ada");
    CHECK(first.ok);
    CHECK(!first.corrupt);
    CHECK(first.data.entries.empty());
    CHECK(!first.data.hasSave);

    std::string error;
    CHECK(store.recordCompletion(1, 2, 2, &error));
    CHECK(store.recordCompletion(2, 12, 8, &error));

    HistoryStore reloaded(paths, LevelCatalog::instance().size());
    HistoryStore::LoadResult second = reloaded.load("Ada");
    CHECK(second.ok);
    CHECK(!second.corrupt);
    CHECK_EQ(second.data.entries.size(), std::size_t{2});
    CHECK_EQ(second.data.entries[0].level, 1);
    CHECK_EQ(second.data.entries[0].moves, 2);
    CHECK_EQ(second.data.entries[0].stars, 3);   // 2 <= 2 * 1.2
    CHECK_EQ(second.data.entries[1].level, 2);
    CHECK_EQ(second.data.entries[1].moves, 12);
    CHECK_EQ(second.data.entries[1].stars, 2);   // 12 <= 8 * 1.5, > 8 * 1.2
    CHECK(reloaded.entryFor(1) != nullptr);
    CHECK(reloaded.entryFor(9) == nullptr);

    fs::remove_all(dir);
}

void testHistoryKeepsBestScoreAndClearsSave() {
    const fs::path dir = makeTempDir("history_best");
    const StoragePaths paths{(dir / "data").string()};
    paths.ensureDirectories();
    HistoryStore store(paths, LevelCatalog::instance().size());

    std::string error;
    CHECK(store.load("Ada").ok);
    CHECK(store.recordCompletion(1, 2, 2, &error));
    CHECK(store.recordCompletion(1, 20, 2, &error));

    HistoryStore reloaded(paths, LevelCatalog::instance().size());
    CHECK(reloaded.load("Ada").ok);
    const HistoryStore::Data& data = reloaded.data();
    CHECK_EQ(data.entries.size(), std::size_t{1});
    CHECK_EQ(data.entries[0].moves, 2);
    CHECK_EQ(data.entries[0].stars, 3);

    SaveGame save(1, 4, {{0, 1}, {}, {}, {}});
    CHECK(store.setSave(save, &error));
    CHECK(store.data().hasSave);

    CHECK(store.recordCompletion(1, 2, 2, &error));
    CHECK(!store.data().hasSave);

    HistoryStore finalCheck(paths, LevelCatalog::instance().size());
    CHECK(finalCheck.load("Ada").ok);
    CHECK(!finalCheck.data().hasSave);

    fs::remove_all(dir);
}

void testHistorySaveRoundTripAndValidation() {
    const fs::path dir = makeTempDir("history_save");
    const StoragePaths paths{(dir / "data").string()};
    paths.ensureDirectories();
    HistoryStore store(paths, LevelCatalog::instance().size());

    std::string error;
    CHECK(store.load("Ada").ok);

    SaveGame save(1, 3, {{0, 1, 2, 3}, {}, {}, {}});
    CHECK(store.setSave(save, &error));
    CHECK(store.data().hasSave);
    CHECK_EQ(store.data().save.moves(), 3);

    HistoryStore reloaded(paths, LevelCatalog::instance().size());
    CHECK(reloaded.load("Ada").ok);
    CHECK(reloaded.data().hasSave);
    CHECK_EQ(reloaded.data().save.level(), 1);
    CHECK_EQ(reloaded.data().save.moves(), 3);
    CHECK_EQ(reloaded.data().save.bottles().size(), std::size_t{4});
    CHECK_EQ(reloaded.data().save.bottles()[0].size(), std::size_t{4});

    // Invalid: bottle larger than the level capacity.
    SaveGame invalid(1, 0, {{0, 0, 0, 0, 0}, {}, {}, {}});
    CHECK(!store.setSave(invalid, &error));
    CHECK(error.find("capacity") != std::string::npos);

    // Invalid: unknown level.
    SaveGame unknown(99, 0, {{0}, {}, {}, {}});
    CHECK(!store.setSave(unknown, &error));

    CHECK(store.clearSave(&error));
    CHECK(!store.data().hasSave);

    fs::remove_all(dir);
}

void testHistoryDetectsCorruption() {
    const fs::path dir = makeTempDir("history_corrupt");
    const StoragePaths paths{(dir / "data").string()};
    paths.ensureDirectories();
    const fs::path file = paths.historyFile("Ada");

    // Missing checksum.
    writeFile(file, "PUZZLE_CORE_HISTORY 1\nname=Ada\nentries=0\n");
    {
        HistoryStore store(paths, 5);
        const auto result = store.load("Ada");
        CHECK(!result.ok);
        CHECK(result.corrupt);
        CHECK(store.isCorrupt());
    }

    // Tampered payload with a stale checksum.
    const std::string payload = historyPayload("Ada", {"LEVEL 1 5 3"});
    writeFile(file, checkedFile(payload));
    {
        std::string content = readFile(file);
        content.replace(content.find("LEVEL 1 5 3"), 1, "9");
        writeFile(file, content);
        HistoryStore store(paths, 5);
        const auto result = store.load("Ada");
        CHECK(!result.ok);
        CHECK(result.corrupt);
        CHECK(result.message.find("checksum") != std::string::npos);
    }

    // Semantically invalid data but a valid checksum.
    const std::string badPayload = historyPayload("Ada", {"LEVEL 1 abc 3"});
    writeFile(file, checkedFile(badPayload));
    {
        HistoryStore store(paths, 5);
        const auto result = store.load("Ada");
        CHECK(!result.ok);
        CHECK(result.corrupt);
        CHECK(result.message.find("invalid") != std::string::npos);
    }

    // Duplicate levels.
    const std::string duplicatePayload = historyPayload("Ada", {"LEVEL 1 5 3", "LEVEL 1 6 2"});
    writeFile(file, checkedFile(duplicatePayload));
    {
        HistoryStore store(paths, 5);
        const auto result = store.load("Ada");
        CHECK(!result.ok);
        CHECK(result.corrupt);
    }

    // Profile mismatch.
    const std::string otherNamePayload = historyPayload("Bob", {"LEVEL 1 5 3"});
    writeFile(file, checkedFile(otherNamePayload));
    {
        HistoryStore store(paths, 5);
        const auto result = store.load("Ada");
        CHECK(!result.ok);
        CHECK(result.corrupt);
    }

    // Save referencing an unknown level with a valid checksum.
    std::string savePayload = historyPayload("Ada", {});
    savePayload += "SAVE 99;0;0:\n";
    writeFile(file, checkedFile(savePayload));
    {
        HistoryStore store(paths, 5);
        const auto result = store.load("Ada");
        CHECK(!result.ok);
        CHECK(result.corrupt);
    }

    fs::remove_all(dir);
}

void testHistoryBackupsCorruptFileBeforeSaving() {
    const fs::path dir = makeTempDir("history_backup");
    const StoragePaths paths{(dir / "data").string()};
    paths.ensureDirectories();
    const fs::path file = paths.historyFile("Ada");

    writeFile(file, "not a valid history at all");
    HistoryStore store(paths, 5);
    const auto result = store.load("Ada");
    CHECK(!result.ok);
    CHECK(result.corrupt);

    std::string error;
    CHECK(store.recordCompletion(1, 4, 2, &error));
    CHECK(error.empty());

    CHECK(fs::exists(fs::path(file.string() + ".corrupt")));
    HistoryStore reloaded(paths, 5);
    const auto reload = reloaded.load("Ada");
    CHECK(reload.ok);
    CHECK(!reload.corrupt);
    CHECK_EQ(reload.data.entries.size(), std::size_t{1});
    CHECK_EQ(reload.data.entries[0].level, 1);

    fs::remove_all(dir);
}

} // namespace

void registerPersistenceTests() {
    test::add("ProfileStore", "validates usernames", testProfileValidation);
    test::add("ProfileStore", "registers, loads and updates profiles", testProfileRegistrationAndPersistence);
    test::add("HistoryStore", "records completions and round trips", testHistoryRoundTrip);
    test::add("HistoryStore", "keeps the best score and clears the save", testHistoryKeepsBestScoreAndClearsSave);
    test::add("HistoryStore", "validates saved games", testHistorySaveRoundTripAndValidation);
    test::add("HistoryStore", "detects corrupt files", testHistoryDetectsCorruption);
    test::add("HistoryStore", "backs up a corrupt file before saving", testHistoryBackupsCorruptFileBeforeSaving);
}