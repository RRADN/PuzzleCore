#pragma once

#include <optional>
#include <vector>

#include "liquidSegment.hpp"

namespace puzzletecore {

// A bottle: a fixed capacity and a stack of liquid segments.
//
// The stack is stored bottom -> top. `push` adds on top, `pop` removes the
// top segment. Pouring is always performed between two bottles and never
// splits a group of equal colors that sits on top.
class Bottle {
public:
    Bottle() = default;

    explicit Bottle(int capacity);

    Bottle(std::vector<Color> colorsBottomToTop, int capacity);

    int capacity() const;
    int size() const;

    bool isEmpty() const;
    bool isFull() const;

    bool canHold(Color color) const;

    // Color of the top segment, or an empty optional when the bottle is empty.
    std::optional<Color> topColor() const;

    // Number of contiguous same-color segments at the top (at least 1 when
    // the bottle is not empty).
    int topRun() const;

    // How many top segments can be poured into `destination` (0 when the
    // pour is not possible: different top color, destination full or no
    // liquid to pour).
    int pourAmount(const Bottle& destination) const;

    bool canPourInto(const Bottle& destination, int& amountOut) const;

    // Returns false when the bottle is full or has no capacity configured.
    bool push(Color color);
    bool push(const LiquidSegment& segment);

    // Removes the top segment. Returns an empty optional when empty.
    std::optional<Color> pop();

    void clear();

    bool isMonochrome() const;

    const std::vector<LiquidSegment>& segments() const;

    bool operator==(const Bottle& other) const;

private:
    std::vector<LiquidSegment> segments_;
    int capacity_ = 0;
};

} // namespace puzzletecore