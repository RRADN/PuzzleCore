#include "gameSession.hpp"

#include <algorithm>
#include <utility>

namespace puzzletecore {

GameSession::GameSession(const Level& level)
    : level_(level), board_(level.createBottles()), moves_(0) {}

GameSession::GameSession(const Level& level, Board board, int moves)
    : level_(level), board_(std::move(board)), moves_(moves) {}

const Level& GameSession::level() const {
    return level_;
}

const Board& GameSession::board() const {
    return board_;
}

int GameSession::moves() const {
    return moves_;
}

bool GameSession::canUndo() const {
    return !undoStack_.empty();
}

int GameSession::pourAmount(int from, int to) const {
    return board_.pourAmount(from, to);
}

bool GameSession::pour(int from, int to) {
    if (!board_.canPour(from, to)) {
        return false;
    }

    undoStack_.push_back(board_);
    board_.pour(from, to);
    ++moves_;
    return true;
}

bool GameSession::undo() {
    if (undoStack_.empty()) {
        return false;
    }

    board_ = undoStack_.back();
    undoStack_.pop_back();
    moves_ = std::max(0, moves_ - 1);
    return true;
}

void GameSession::restart() {
    board_ = Board(level_.createBottles());
    moves_ = 0;
    undoStack_.clear();
}

bool GameSession::isSolved() const {
    return board_.isSolved();
}

SaveGame GameSession::toSave() const {
    std::vector<std::vector<Color>> bottles;
    bottles.reserve(static_cast<std::size_t>(board_.count()));

    for (const Bottle& bottle : board_.bottles()) {
        std::vector<Color> colors;
        colors.reserve(static_cast<std::size_t>(bottle.size()));
        for (const LiquidSegment& segment : bottle.segments()) {
            colors.push_back(segment.color);
        }
        bottles.push_back(std::move(colors));
    }

    return SaveGame(level_.id(), moves_, std::move(bottles));
}

bool GameSession::fromSave(const SaveGame& save,
                          const LevelCatalog& catalog,
                          GameSession* out,
                          std::string* error) {
    if (out == nullptr) {
        if (error) *error = "Null output session";
        return false;
    }

    const Level* level = catalog.find(save.level());
    if (level == nullptr) {
        if (error) *error = "Save references an unknown level";
        return false;
    }
    if (save.moves() < 0) {
        if (error) *error = "Save moves cannot be negative";
        return false;
    }
    if (save.bottles().size() != static_cast<std::size_t>(level->bottleCount())) {
        if (error) *error = "Save has an invalid bottle count";
        return false;
    }

    std::vector<Bottle> bottles = level->createBottles();
    for (std::size_t i = 0; i < bottles.size(); ++i) {
        const std::vector<Color>& colors = save.bottles()[i];
        if (static_cast<int>(colors.size()) > level->capacity()) {
            if (error) *error = "Save bottle exceeds capacity";
            return false;
        }
        bottles[i] = Bottle(colors, level->capacity());
    }

    *out = GameSession(*level, Board(std::move(bottles)), save.moves());
    return true;
}

} // namespace puzzletecore