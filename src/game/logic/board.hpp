#pragma once

#include <vector>

#include "bottle.hpp"

namespace puzzletecore {

// A grid of bottles and the pour operations performed over them.
//
// The board owns the state only. Move counting and undo history belong to
// GameSession so a board can be reused as a plain value object.
class Board {
public:
    Board() = default;

    explicit Board(std::vector<Bottle> bottles);

    const std::vector<Bottle>& bottles() const;
    Bottle& at(int index);
    const Bottle& at(int index) const;

    int count() const;

    bool validIndex(int index) const;

    bool canPour(int from, int to) const;

    // Number of segments a pour would move (0 when impossible). Does not
    // modify the board.
    int pourAmount(int from, int to) const;

    // Pours as many top segments as possible. Returns the number of segments
    // moved, or 0 when the pour is invalid.
    int pour(int from, int to);

    // A level is solved when no bottle contains more than one color.
    // Empty bottles and bottles with a single color are valid end states.
    bool isSolved() const;

private:
    std::vector<Bottle> bottles_;
};

} // namespace puzzletecore