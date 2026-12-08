#include "starRating.hpp"

namespace puzzletecore {

int StarRating::calculate(int moves, int minMoves) {
    if (minMoves <= 0) {
        return 1;
    }
    if (moves < 0) {
        moves = 0;
    }

    // moves <= minMoves * 1.2  ->  moves * 10 <= minMoves * 12
    if (moves * 10 <= minMoves * 12) {
        return 3;
    }
    // moves <= minMoves * 1.5  ->  moves * 10 <= minMoves * 15
    if (moves * 10 <= minMoves * 15) {
        return 2;
    }
    return 1;
}

} // namespace puzzletecore