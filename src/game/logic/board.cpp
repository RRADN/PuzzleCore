#include "board.hpp"

#include <stdexcept>
#include <utility>

namespace puzzletecore {

Board::Board(std::vector<Bottle> bottles) : bottles_(std::move(bottles)) {}

const std::vector<Bottle>& Board::bottles() const {
    return bottles_;
}

Bottle& Board::at(int index) {
    if (!validIndex(index)) {
        throw std::out_of_range("Board index out of range");
    }
    return bottles_[static_cast<std::size_t>(index)];
}

const Bottle& Board::at(int index) const {
    if (!validIndex(index)) {
        throw std::out_of_range("Board index out of range");
    }
    return bottles_[static_cast<std::size_t>(index)];
}

int Board::count() const {
    return static_cast<int>(bottles_.size());
}

bool Board::validIndex(int index) const {
    return index >= 0 && index < static_cast<int>(bottles_.size());
}

bool Board::canPour(int from, int to) const {
    if (!validIndex(from) || !validIndex(to) || from == to) {
        return false;
    }
    int amount = 0;
    return bottles_[static_cast<std::size_t>(from)]
        .canPourInto(bottles_[static_cast<std::size_t>(to)], amount);
}

int Board::pourAmount(int from, int to) const {
    if (!canPour(from, to)) {
        return 0;
    }
    int amount = 0;
    bottles_[static_cast<std::size_t>(from)]
        .canPourInto(bottles_[static_cast<std::size_t>(to)], amount);
    return amount;
}

int Board::pour(int from, int to) {
    if (!canPour(from, to)) {
        return 0;
    }

    int amount = 0;
    Bottle& source = bottles_[static_cast<std::size_t>(from)];
    Bottle& destination = bottles_[static_cast<std::size_t>(to)];
    source.canPourInto(destination, amount);

    for (int i = 0; i < amount; ++i) {
        const std::optional<Color> color = source.pop();
        if (!color.has_value()) {
            break;
        }
        destination.push(*color);
    }

    return amount;
}

bool Board::isSolved() const {
    for (const Bottle& bottle : bottles_) {
        if (!bottle.isEmpty() && !bottle.isMonochrome()) {
            return false;
        }
    }
    return true;
}

} // namespace puzzletecore