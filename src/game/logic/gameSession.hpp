#pragma once

#include <string>
#include <vector>

#include "board.hpp"
#include "level.hpp"
#include "levelCatalog.hpp"
#include "saveGame.hpp"

namespace puzzletecore {

// Active match: a level, its board, the move counter and the undo stack.
//
// Every successful pour is pushed onto the undo stack. `undo` restores the
// previous board and reduces the counter by one, never below zero
// (requirements RQF15 / RQNF26).
class GameSession {
public:
    GameSession() = default;

    explicit GameSession(const Level& level);

    const Level& level() const;
    const Board& board() const;
    int moves() const;
    bool canUndo() const;

    // Number of segments a pour would move right now (0 when impossible).
    // Used by the animation; it does not modify the board.
    int pourAmount(int from, int to) const;

    bool pour(int from, int to);

    // Restores the previous state and decrements the move counter by one.
    // Returns false when there is nothing to undo.
    bool undo();

    void restart();

    bool isSolved() const;

    SaveGame toSave() const;

    // Rebuilds a session from a save. Validates the level number, the bottle
    // count, the capacity and the move counter before assigning `out`.
    static bool fromSave(const SaveGame& save,
                         const LevelCatalog& catalog,
                         GameSession* out,
                         std::string* error);

private:
    GameSession(const Level& level, Board board, int moves);

    Level level_;
    Board board_;
    int moves_ = 0;
    std::vector<Board> undoStack_;
};

} // namespace puzzletecore