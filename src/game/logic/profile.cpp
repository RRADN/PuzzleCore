#include "profile.hpp"

#include <utility>

namespace puzzletecore {

Profile::Profile(std::string name, std::int64_t createdAt, int lastLevel)
    : name_(std::move(name)), createdAt_(createdAt), lastLevel_(lastLevel) {}

const std::string& Profile::name() const {
    return name_;
}

std::int64_t Profile::createdAt() const {
    return createdAt_;
}

int Profile::lastLevel() const {
    return lastLevel_;
}

void Profile::setLastLevel(int lastLevel) {
    lastLevel_ = lastLevel;
}

} // namespace puzzletecore