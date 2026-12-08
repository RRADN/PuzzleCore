#include "levelCatalog.hpp"

#include <utility>

namespace puzzletecore {

namespace {

Level make(int id,
           const char* name,
           int capacity,
           std::vector<std::vector<Color>> bottles,
           int minMoves) {
    return Level(id, std::string(name), capacity, std::move(bottles), minMoves);
}

} // namespace

LevelCatalog::LevelCatalog(std::vector<Level> levels) : levels_(std::move(levels)) {}

const LevelCatalog& LevelCatalog::instance() {
    static const LevelCatalog catalog = []() {
        std::vector<Level> levels;
        levels.push_back(make(1, "First Pour", 4, {
            {0, 0, 1, 1},
            {2, 2, 3, 3},
            {},
            {}
        }, 2));

        levels.push_back(make(2, "Sorting Day", 4, {
            {0, 0, 1, 1},
            {2, 2, 3, 3},
            {1, 2, 0, 3},
            {},
            {}
        }, 5));

        levels.push_back(make(3, "Four Colors", 4, {
            {0, 0, 1, 1},
            {2, 2, 3, 3},
            {0, 1, 2, 3},
            {1, 0, 3, 2},
            {},
            {}
        }, 8));

        levels.push_back(make(4, "Five Deep", 5, {
            {0, 0, 1, 1, 2},
            {2, 3, 3, 4, 4},
            {0, 1, 2, 3, 4},
            {1, 0, 4, 2, 3},
            {3, 4, 0, 1, 2},
            {},
            {}
        }, 16));

        levels.push_back(make(5, "Six Shooter", 6, {
            {0, 0, 1, 1, 2, 2},
            {3, 3, 4, 4, 5, 5},
            {0, 1, 2, 3, 4, 5},
            {1, 0, 3, 2, 5, 4},
            {2, 3, 0, 4, 1, 5},
            {4, 5, 1, 0, 3, 2},
            {},
            {}
        }, 24));

        return LevelCatalog(std::move(levels));
    }();
    return catalog;
}

std::size_t LevelCatalog::size() const {
    return levels_.size();
}

const Level& LevelCatalog::at(std::size_t index) const {
    return levels_.at(index);
}

const Level* LevelCatalog::find(int levelNumber) const {
    if (levelNumber < 1 || static_cast<std::size_t>(levelNumber) > levels_.size()) {
        return nullptr;
    }
    return &levels_[static_cast<std::size_t>(levelNumber - 1)];
}

} // namespace puzzletecore