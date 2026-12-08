#include "profileStore.hpp"

#include "util/fileUtils.hpp"
#include "util/textUtils.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <sstream>
#include <vector>

namespace puzzletecore {

namespace {

std::int64_t nowEpochSeconds() {
    using Clock = std::chrono::system_clock;
    return std::chrono::duration_cast<std::chrono::seconds>(
               Clock::now().time_since_epoch())
        .count();
}

std::string profileContent(const Profile& profile) {
    std::ostringstream out;
    out << "PUZZLE_CORE_PROFILE 1\n";
    out << "name=" << profile.name() << "\n";
    out << "created=" << profile.createdAt() << "\n";
    out << "last_level=" << profile.lastLevel() << "\n";
    return out.str();
}

bool parseProfileContent(const std::string& content,
                         const std::string& expectedName,
                         Profile* out,
                         std::string* error) {
    std::vector<std::string> lines = split(content, '\n');
    if (!lines.empty() && lines.back().empty()) {
        lines.pop_back();
    }

    if (lines.size() != 4 || lines[0] != "PUZZLE_CORE_PROFILE 1") {
        if (error) *error = "Profile file has an invalid header or is incomplete";
        return false;
    }

    std::string name;
        long long createdAt = 0;
        long long lastLevelValue = 0;

        auto readField = [&](const std::string& line, const std::string& key,
                             bool isText, std::string* text, long long* number) -> bool {
            const std::string prefix = key + "=";
            if (line.rfind(prefix, 0) != 0) {
                return false;
            }
            const std::string value = line.substr(prefix.size());
            if (isText) {
                *text = value;
            } else if (!parseInt64(value, number)) {
                return false;
            }
            return true;
        };

        if (!readField(lines[1], "name", true, &name, nullptr) ||
            !readField(lines[2], "created", false, nullptr, &createdAt) ||
            !readField(lines[3], "last_level", false, nullptr, &lastLevelValue) ||
            name != expectedName ||
            lastLevelValue < 1) {
            if (error) *error = "Profile file contains incomplete or invalid data";
            return false;
        }

        if (out) {
            *out = Profile(name, createdAt, static_cast<int>(lastLevelValue));
        }
        return true;
}

} // namespace

ProfileStore::ProfileStore(const StoragePaths& paths) : paths_(paths) {}

bool ProfileStore::isValidName(const std::string& name, std::string* error) {
    if (name.empty()) {
        if (error) *error = "Username cannot be empty";
        return false;
    }
    if (name.size() < 3 || name.size() > 20) {
        if (error) *error = "Username must be between 3 and 20 characters";
        return false;
    }
    if (!isAsciiAlphanumeric(name)) {
        if (error) *error = "Username can only contain ASCII letters and numbers";
        return false;
    }
    return true;
}

bool ProfileStore::exists(const std::string& name) const {
    return pathExists(paths_.profileFile(name));
}

bool ProfileStore::list(std::vector<std::string>* out) const {
    std::vector<std::string> names;
    std::error_code ec;
    if (!std::filesystem::is_directory(paths_.profilesDir(), ec)) {
        if (out) *out = names;
        return true;
    }

    for (std::filesystem::directory_iterator it(paths_.profilesDir(), ec), end; it != end; it.increment(ec)) {
        if (ec) {
            break;
        }
        std::error_code fileEc;
        if (!it->is_regular_file(fileEc)) {
            continue;
        }
        const std::string filename = it->path().filename().string();
        const std::string suffix = ".profile";
        if (filename.size() > suffix.size() &&
            filename.compare(filename.size() - suffix.size(), suffix.size(), suffix) == 0) {
            names.push_back(filename.substr(0, filename.size() - suffix.size()));
        }
    }

    std::sort(names.begin(), names.end());
    if (out) {
        *out = std::move(names);
    }
    return true;
}

bool ProfileStore::load(const std::string& name, Profile* out, std::string* error) const {
    std::string content;
    if (!readTextFile(paths_.profileFile(name), &content, error)) {
        return false;
    }
    return parseProfileContent(content, name, out, error);
}

bool ProfileStore::create(const Profile& profile, std::string* error) {
    if (exists(profile.name())) {
        if (error) *error = "That username is already taken";
        return false;
    }
    return writeTextFileAtomic(paths_.profileFile(profile.name()), profileContent(profile), error);
}

bool ProfileStore::save(const Profile& profile, std::string* error) {
    return writeTextFileAtomic(paths_.profileFile(profile.name()), profileContent(profile), error);
}

bool ProfileStore::registerProfile(const std::string& name, Profile* out, std::string* error) {
    std::string validationError;
    if (!isValidName(name, &validationError)) {
        if (error) *error = validationError;
        return false;
    }
    if (exists(name)) {
        if (error) *error = "That username is already taken";
        return false;
    }

    Profile profile(name, nowEpochSeconds(), 1);
    if (!create(profile, error)) {
        return false;
    }
    if (!saveLast(name, error)) {
        return false;
    }

    if (out) {
        *out = profile;
    }
    return true;
}

bool ProfileStore::loadLast(Profile* out, std::string* error) const {
    std::string content;
    if (!readTextFile(paths_.settingsFile(), &content, error)) {
        return false;
    }

    std::string name;
    std::istringstream input(content);
    std::string line;
    while (std::getline(input, line)) {
        if (line.rfind("last_profile=", 0) == 0) {
            name = trim(line.substr(13));
            break;
        }
    }

    std::string nameError;
    if (!isValidName(name, &nameError)) {
        if (error) *error = "Saved profile name is invalid";
        return false;
    }

    Profile profile;
    if (!load(name, &profile, error)) {
        return false;
    }
    if (out) {
        *out = profile;
    }
    return true;
}

bool ProfileStore::saveLast(const std::string& name, std::string* error) const {
    std::string validationError;
    if (!isValidName(name, &validationError)) {
        if (error) *error = "Cannot save an invalid profile name";
        return false;
    }
    return writeTextFileAtomic(paths_.settingsFile(), "last_profile=" + name + "\n", error);
}

} // namespace puzzletecore