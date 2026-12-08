#pragma once

#include <SDL3/SDL_render.h>

#include <cmath>

#include "../logic/bottle.hpp"

namespace puzzletecore {

// Visual state of the liquid transfer animation. It keeps a snapshot of the
// source and destination before the pour so the renderer can interpolate the
// liquid between both bottles. The logic updates the board immediately; this
// class only affects what is drawn.
class PourAnimation {
public:
    void start(int from,
               int to,
               int amount,
               Color color,
               const Bottle& sourceBefore,
               const Bottle& destinationBefore,
               float duration = 0.18f);

    void update(float deltaTime);
    void reset();

    bool active() const;
    float progress() const;
    int from() const;
    int to() const;
    int amount() const;
    int moved() const;
    Color color() const;
    const Bottle& sourceBefore() const;
    const Bottle& destinationBefore() const;

private:
    bool active_ = false;
    int from_ = -1;
    int to_ = -1;
    int amount_ = 0;
    Color color_ = 0;
    Bottle sourceBefore_;
    Bottle destinationBefore_;
    float elapsed_ = 0.0f;
    float duration_ = 0.18f;
};

} // namespace puzzletecore