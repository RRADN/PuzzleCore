#pragma once

#include <SDL3/SDL_render.h>

#include <vector>

struct Render;

namespace puzzletecore {

class Board;
class PourAnimation;

// Draws the bottle row, liquid levels, hover/selection highlights and the
// transient pour animation. Layout is fixed for the 1920x1080 design size.
class BoardRenderer {
public:
    void layout(const Board& board);

    void draw(Render& render,
              const Board& board,
              const PourAnimation& animation,
              int selected,
              int hovered) const;

    int hitTest(float x, float y) const;

    const std::vector<SDL_FRect>& rects() const;

private:
    std::vector<SDL_FRect> rects_;
};

} // namespace puzzletecore