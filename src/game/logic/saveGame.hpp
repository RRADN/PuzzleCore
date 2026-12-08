#pragma once

#include <string>
#include <vector>

#include "liquidSegment.hpp"

namespace puzzletecore {

// Serialized in-progress game: which level, how many moves were made and the
// exact contents of every bottle. Saved on every action and on exit
// (RQF13/RQNF20) so the match can be resumed (RQF14).
class SaveGame {
public:
    SaveGame() = default;
    SaveGame(int level, int moves, std::vector<std::vector<Color>> colorsBottomToTop);

    int level() const;
    int moves() const;
    const std::vector<std::vector<Color>>& bottles() const;

    // Single line: level;moves;bottle0;bottle1;...
    // Each bottle is count:c1,c2,... with the first color at the bottom.
    // An empty bottle is "0:".
    std::string encode() const;

    // Strict parser: rejects incomplete data, invalid numbers and malformed
    // bottles. Level/capacity validation is done by the caller (HistoryStore).
    static bool decode(const std::string& text, SaveGame* out, std::string* error);

private:
    int level_ = 0;
    int moves_ = 0;
    std::vector<std::vector<Color>> bottles_;
};

} // namespace puzzletecore