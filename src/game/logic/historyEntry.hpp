#pragma once

namespace puzzletecore {

// One completed level stored in the profile history.
struct HistoryEntry {
    int level = 0;
    int moves = 0;
    int stars = 0;
};

} // namespace puzzletecore