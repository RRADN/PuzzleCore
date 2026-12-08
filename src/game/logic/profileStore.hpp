#pragma once

#include <string>
#include <vector>

#include "profile.hpp"
#include "storagePaths.hpp"

namespace puzzletecore {

// Registration and persistence of profiles.
//
// Responsibilities:
//   - validate usernames (RQF1, RQNF1-RQNF4)
//   - create/load one independent file per profile (RQF2, RQNF5)
//   - remember the last profile used (settings file) so the game can resume
class ProfileStore {
public:
    explicit ProfileStore(const StoragePaths& paths);

    // RQNF1-RQNF3 plus the character checks used by the registration form.
    static bool isValidName(const std::string& name, std::string* error = nullptr);

    bool exists(const std::string& name) const;
    bool list(std::vector<std::string>* out) const;

    bool load(const std::string& name, Profile* out, std::string* error) const;
    bool create(const Profile& profile, std::string* error);
    bool save(const Profile& profile, std::string* error);

    // Validates, checks uniqueness, writes the profile and marks it as the
    // last used one. `out` receives the created profile.
    bool registerProfile(const std::string& name, Profile* out, std::string* error);

    bool loadLast(Profile* out, std::string* error) const;
    bool saveLast(const std::string& name, std::string* error) const;

private:
    StoragePaths paths_;
};

} // namespace puzzletecore