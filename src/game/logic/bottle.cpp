#include "bottle.hpp"

#include <algorithm>
#include <stdexcept>

namespace puzzletecore {

Bottle::Bottle(int capacity) : capacity_(capacity) {
    if (capacity_ < 0) {
        throw std::invalid_argument("Bottle capacity cannot be negative");
    }
}

Bottle::Bottle(std::vector<Color> colorsBottomToTop, int capacity)
    : segments_(), capacity_(capacity) {
    if (capacity_ < 0) {
        throw std::invalid_argument("Bottle capacity cannot be negative");
    }
    if (static_cast<int>(colorsBottomToTop.size()) > capacity_) {
        throw std::invalid_argument("Bottle initial contents exceed capacity");
    }
    segments_.reserve(colorsBottomToTop.size());
    for (Color color : colorsBottomToTop) {
        segments_.push_back(LiquidSegment{color});
    }
}

int Bottle::capacity() const {
    return capacity_;
}

int Bottle::size() const {
    return static_cast<int>(segments_.size());
}

bool Bottle::isEmpty() const {
    return segments_.empty();
}

bool Bottle::isFull() const {
    return capacity_ > 0 && static_cast<int>(segments_.size()) >= capacity_;
}

bool Bottle::canHold(Color color) const {
    (void)color;
    return !isFull();
}

std::optional<Color> Bottle::topColor() const {
    if (segments_.empty()) {
        return std::nullopt;
    }
    return segments_.back().color;
}

int Bottle::topRun() const {
    if (segments_.empty()) {
        return 0;
    }

    const Color color = segments_.back().color;
    int run = 1;
    for (int i = static_cast<int>(segments_.size()) - 2; i >= 0; --i) {
        if (segments_[static_cast<std::size_t>(i)].color != color) {
            break;
        }
        ++run;
    }
    return run;
}

int Bottle::pourAmount(const Bottle& destination) const {
    if (segments_.empty() || destination.isFull()) {
        return 0;
    }

    const std::optional<Color> color = topColor();
    if (!color.has_value()) {
        return 0;
    }
    if (!destination.isEmpty() && destination.topColor() != color) {
        return 0;
    }

    const int space = destination.capacity_ - static_cast<int>(destination.segments_.size());
    return std::min(topRun(), space);
}

bool Bottle::canPourInto(const Bottle& destination, int& amountOut) const {
    const int amount = pourAmount(destination);
    amountOut = amount;
    return amount > 0;
}

bool Bottle::push(Color color) {
    return push(LiquidSegment{color});
}

bool Bottle::push(const LiquidSegment& segment) {
    if (capacity_ <= 0 || isFull()) {
        return false;
    }
    segments_.push_back(segment);
    return true;
}

std::optional<Color> Bottle::pop() {
    if (segments_.empty()) {
        return std::nullopt;
    }
    const Color color = segments_.back().color;
    segments_.pop_back();
    return color;
}

void Bottle::clear() {
    segments_.clear();
}

bool Bottle::isMonochrome() const {
    if (segments_.size() <= 1) {
        return true;
    }

    const Color color = segments_.front().color;
    for (const LiquidSegment& segment : segments_) {
        if (segment.color != color) {
            return false;
        }
    }
    return true;
}

const std::vector<LiquidSegment>& Bottle::segments() const {
    return segments_;
}

bool Bottle::operator==(const Bottle& other) const {
    return capacity_ == other.capacity_ && segments_ == other.segments_;
}

} // namespace puzzletecore