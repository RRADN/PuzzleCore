#pragma once

#include <cstdint>
#include <string>

namespace puzzletecore {

// Registered player profile. The profile itself is stored in an independent
// file per name (requirement RQNF5).
class Profile {
public:
    Profile() = default;
    Profile(std::string name, std::int64_t createdAt, int lastLevel);

    const std::string& name() const;
    std::int64_t createdAt() const;
    int lastLevel() const;

    // Highest unlocked level (the next level the player may start).
    void setLastLevel(int lastLevel);

private:
    std::string name_;
    std::int64_t createdAt_ = 0;
    int lastLevel_ = 1;
};

} // namespace puzzletecore