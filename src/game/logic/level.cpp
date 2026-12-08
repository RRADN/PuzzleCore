#include "level.hpp"

#include <stdexcept>
#include <utility>

namespace puzzletecore {

Level::Level(int id,
             std::string name,
             int capacity,
             std::vector<std::vector<Color>> colorsBottomToTop,
             int minMoves)
    : id_(id),
      name_(std::move(name)),
      capacity_(capacity),
      initial_(std::move(colorsBottomToTop)),
      minMoves_(minMoves) {
    if (id_ <= 0) {
        throw std::invalid_argument("Level id must be positive");
    }
    if (capacity_ <= 0) {
        throw std::invalid_argument("Level capacity must be positive");
    }
    if (minMoves_ <= 0) {
        throw std::invalid_argument("Level minMoves must be positive");
    }
    if (initial_.empty()) {
        throw std::invalid_argument("Level must contain at least one bottle");
    }
    for (const auto& bottle : initial_) {
        if (static_cast<int>(bottle.size()) > capacity_) {
            throw std::invalid_argument("Level bottle exceeds capacity");
        }
    }
}

int Level::id() const {
    return id_;
}

const std::string& Level::name() const {
    return name_;
}

int Level::capacity() const {
    return capacity_;
}

int Level::bottleCount() const {
    return static_cast<int>(initial_.size());
}

int Level::minMoves() const {
    return minMoves_;
}

const std::vector<std::vector<Color>>& Level::initialBottles() const {
    return initial_;
}

std::vector<Bottle> Level::createBottles() const {
    std::vector<Bottle> bottles;
    bottles.reserve(initial_.size());
    for (const auto& colors : initial_) {
        bottles.emplace_back(colors, capacity_);
    }
    return bottles;
}

} // namespace puzzletecore