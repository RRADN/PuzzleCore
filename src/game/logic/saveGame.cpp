#include "saveGame.hpp"

#include "util/textUtils.hpp"

#include <stdexcept>
#include <utility>

namespace puzzletecore {

SaveGame::SaveGame(int level,
                   int moves,
                   std::vector<std::vector<Color>> colorsBottomToTop)
    : level_(level), moves_(moves), bottles_(std::move(colorsBottomToTop)) {
    if (level_ <= 0) {
        throw std::invalid_argument("Save level must be positive");
    }
    if (moves_ < 0) {
        throw std::invalid_argument("Save moves cannot be negative");
    }
    if (bottles_.empty()) {
        throw std::invalid_argument("Save must contain at least one bottle");
    }
    for (const auto& bottle : bottles_) {
        if (bottle.size() > 64u) {
            throw std::invalid_argument("Save bottle is too large");
        }
    }
}

int SaveGame::level() const {
    return level_;
}

int SaveGame::moves() const {
    return moves_;
}

const std::vector<std::vector<Color>>& SaveGame::bottles() const {
    return bottles_;
}

std::string SaveGame::encode() const {
    std::string result = std::to_string(level_) + ";" + std::to_string(moves_);

    for (const auto& bottle : bottles_) {
        std::vector<std::string> colors;
        colors.reserve(bottle.size());
        for (Color color : bottle) {
            colors.push_back(std::to_string(color));
        }
        result += ";" + std::to_string(bottle.size()) + ":" + join(colors, ",");
    }

    return result;
}

bool SaveGame::decode(const std::string& text, SaveGame* out, std::string* error) {
    if (out == nullptr) {
        if (error) *error = "Null save output";
        return false;
    }

    const std::vector<std::string> parts = split(text, ';');
    if (parts.size() < 3) {
        if (error) *error = "Save is incomplete";
        return false;
    }

    int level = 0;
    int moves = 0;
    if (!parseInt(parts[0], &level) || !parseInt(parts[1], &moves) || level <= 0 || moves < 0) {
        if (error) *error = "Save contains invalid level or moves";
        return false;
    }

    std::vector<std::vector<Color>> bottles;
    bottles.reserve(parts.size() - 2);

    for (std::size_t i = 2; i < parts.size(); ++i) {
        const std::string part = parts[i];
        const std::size_t colon = part.find(':');
        if (colon == std::string::npos) {
            if (error) *error = "Save bottle has an invalid format";
            return false;
        }

        int count = 0;
        if (!parseInt(part.substr(0, colon), &count) || count < 0 || count > 64) {
            if (error) *error = "Save bottle has an invalid segment count";
            return false;
        }

        std::vector<Color> bottle;
        if (count == 0) {
            if (!part.substr(colon + 1).empty()) {
                if (error) *error = "Save empty bottle contains colors";
                return false;
            }
        } else {
            const std::vector<std::string> colors = split(part.substr(colon + 1), ',');
            if (colors.size() != static_cast<std::size_t>(count)) {
                if (error) *error = "Save bottle segment count does not match its colors";
                return false;
            }
            for (const std::string& text : colors) {
                int color = 0;
                if (!parseInt(text, &color) || color > 255) {
                    if (error) *error = "Save bottle contains an invalid color";
                    return false;
                }
                bottle.push_back(static_cast<Color>(color));
            }
        }
        bottles.push_back(std::move(bottle));
    }

    if (bottles.empty()) {
        if (error) *error = "Save has no bottles";
        return false;
    }

    *out = SaveGame(level, moves, std::move(bottles));
    return true;
}

} // namespace puzzletecore