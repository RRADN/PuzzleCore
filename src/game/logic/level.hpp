#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "bottle.hpp"

namespace puzzletecore {

// Immutable definition of one level. Level data (bottles, colors, capacity)
// is produced by the level generator module, which is intentionally not part
// of this build; the catalog ships a small set of hand authored levels that
// follow exactly the same contract.
class Level {
public:
    Level() = default;

    Level(int id,
          std::string name,
          int capacity,
          std::vector<std::vector<Color>> colorsBottomToTop,
          int minMoves);

    int id() const;
    const std::string& name() const;
    int capacity() const;
    int bottleCount() const;
    int minMoves() const;

    const std::vector<std::vector<Color>>& initialBottles() const;

    // Builds the mutable bottles of a fresh board, in the same order as the
    // initial data.
    std::vector<Bottle> createBottles() const;

private:
    int id_ = 0;
    std::string name_;
    int capacity_ = 0;
    std::vector<std::vector<Color>> initial_;
    int minMoves_ = 0;
};

} // namespace puzzletecore