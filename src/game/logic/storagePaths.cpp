#include "storagePaths.hpp"

#include <filesystem>
#include <system_error>
#include <utility>

namespace puzzletecore {

StoragePaths::StoragePaths(std::string root) {
    if (!root.empty() && root.back() != '/' && root.back() != '\\') {
        root += '/';
    }
    root_ = std::move(root);
}

const std::string& StoragePaths::root() const {
    return root_;
}

std::string StoragePaths::profilesDir() const {
    return root_ + "profiles/";
}

std::string StoragePaths::historyDir() const {
    return root_ + "history/";
}

std::string StoragePaths::profileFile(const std::string& name) const {
    return profilesDir() + name + ".profile";
}

std::string StoragePaths::historyFile(const std::string& name) const {
    return historyDir() + name + ".history";
}

std::string StoragePaths::settingsFile() const {
    return root_ + "settings.txt";
}

void StoragePaths::ensureDirectories() const {
    std::error_code ignored;
    std::filesystem::create_directories(profilesDir(), ignored);
    ignored.clear();
    std::filesystem::create_directories(historyDir(), ignored);
}

} // namespace puzzletecore