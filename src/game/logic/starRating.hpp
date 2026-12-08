#pragma once

namespace puzzletecore {

// Star rating rules (RQF11 / RQNF22):
//   3 stars: moves <= minMoves * 1.2
//   2 stars: moves <= minMoves * 1.5
//   1 star:  anything else
// The comparison is done with integers to avoid floating point rounding.
class StarRating {
public:
    static int calculate(int moves, int minMoves);
};

} // namespace puzzletecore