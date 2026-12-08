#pragma once

#include <cstddef>
#include <vector>

#include "level.hpp"

namespace puzzletecore {

// Accessor for the static level set. The level generator module will replace
// the contents without changing this interface.
class LevelCatalog {
public:
    static const LevelCatalog& instance();

    std::size_t size() const;
    const Level& at(std::size_t index) const;

    // 1-based level number used by the UI, history and saves. Returns nullptr
    // when the number is out of range.
    const Level* find(int levelNumber) const;

private:
    explicit LevelCatalog(std::vector<Level> levels);

    std::vector<Level> levels_;
};

} // namespace puzzletecore