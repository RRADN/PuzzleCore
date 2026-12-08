#pragma once

namespace puzzletecore {

using Color = unsigned char;

// A single unit of liquid. Segments inside a bottle are ordered from the
// bottom (index 0) to the top (back of the container), so a pour only ever
// touches the back of the vector.
struct LiquidSegment {
    Color color = 0;

    explicit LiquidSegment(Color color = 0) : color(color) {}

    bool operator==(const LiquidSegment& other) const {
        return color == other.color;
    }
};

} // namespace puzzletecore